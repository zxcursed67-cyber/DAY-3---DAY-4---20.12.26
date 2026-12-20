from pathlib import Path
import struct
import os
import tempfile

MAGIC = b"TINYDB01"
HEADER_SIZE = len(MAGIC)
RECORD_HEADER = struct.Struct("<IIB")
MAX_KEY_SIZE = 1_000_000
MAX_VALUE_SIZE = 64_000_000


class TinyDB:
    def __init__(self, filename):
        self.path = Path(filename)
        self.index = {}
        self._open_or_create()
        self._rebuild_index()

    def _open_or_create(self):
        if not self.path.exists() or self.path.stat().st_size == 0:
            with self.path.open("wb") as f:
                f.write(MAGIC)
                f.flush()
                os.fsync(f.fileno())
        with self.path.open("rb") as f:
            if f.read(HEADER_SIZE) != MAGIC:
                raise ValueError("Not a TinyDB file: bad magic header")

    def _rebuild_index(self):
        self.index.clear()
        with self.path.open("rb") as f:
            f.seek(HEADER_SIZE)
            while True:
                raw = f.read(RECORD_HEADER.size)
                if raw == b"":
                    break
                if len(raw) != RECORD_HEADER.size:
                    raise ValueError("Truncated record header")
                key_size, value_size, deleted = RECORD_HEADER.unpack(raw)
                if key_size > MAX_KEY_SIZE or value_size > MAX_VALUE_SIZE:
                    raise ValueError("Unreasonable record length")
                key_bytes = f.read(key_size)
                value_offset = f.tell()
                value_bytes = f.read(value_size)
                if len(key_bytes) != key_size or len(value_bytes) != value_size:
                    raise ValueError("Truncated record body")
                key = key_bytes.decode("utf-8")
                if deleted:
                    self.index.pop(key, None)
                else:
                    self.index[key] = (value_offset, value_size)

    def put(self, key, value):
        if not isinstance(key, str) or not key:
            raise ValueError("Key must be a non-empty string")
        if not isinstance(value, str):
            raise TypeError("Value must be a string")
        key_bytes = key.encode("utf-8")
        value_bytes = value.encode("utf-8")
        if len(key_bytes) > MAX_KEY_SIZE or len(value_bytes) > MAX_VALUE_SIZE:
            raise ValueError("Record is too large")
        with self.path.open("ab") as f:
            f.write(RECORD_HEADER.pack(len(key_bytes), len(value_bytes), 0))
            f.write(key_bytes)
            value_offset = f.tell()
            f.write(value_bytes)
            f.flush()
            os.fsync(f.fileno())
        self.index[key] = (value_offset, len(value_bytes))

    def get(self, key):
        location = self.index.get(key)
        if location is None:
            return None
        offset, size = location
        with self.path.open("rb") as f:
            f.seek(offset)
            data = f.read(size)
        if len(data) != size:
            raise ValueError("Value is truncated")
        return data.decode("utf-8")

    def delete(self, key):
        if key not in self.index:
            return False
        key_bytes = key.encode("utf-8")
        with self.path.open("ab") as f:
            f.write(RECORD_HEADER.pack(len(key_bytes), 0, 1))
            f.write(key_bytes)
            f.flush()
            os.fsync(f.fileno())
        del self.index[key]
        return True

    def items(self):
        for key in list(self.index):
            yield key, self.get(key)

    def compact(self):
        fd, temp_name = tempfile.mkstemp(dir=self.path.parent, prefix=self.path.name + ".")
        os.close(fd)
        temp_path = Path(temp_name)
        try:
            fresh = TinyDB.__new__(TinyDB)
            fresh.path = temp_path
            fresh.index = {}
            with temp_path.open("wb") as f:
                f.write(MAGIC)
            for key, value in self.items():
                fresh.put(key, value)
            os.replace(temp_path, self.path)
            self._rebuild_index()
        finally:
            if temp_path.exists():
                temp_path.unlink()

    def check(self):
        old = self.index.copy()
        self._rebuild_index()
        return old == self.index

    def size(self):
        return self.path.stat().st_size


def demo():
    db = TinyDB("students.tdb")
    print("Initial size:", db.size())
    db.put("student:101", "Anna;Group=IT-31")
    db.put("student:102", "Boris;Group=IT-31")
    db.put("student:103", "Vika;Group=IT-32")
    db.put("student:101", "Anna;Group=IT-32")
    print("student:101 =", db.get("student:101"))
    print("student:999 =", db.get("student:999"))
    print("All records:")
    for key, value in db.items():
        print(" ", key, "=>", value)
    print("Delete student:102:", db.delete("student:102"))
    print("Delete missing key:", db.delete("student:999"))
    print("Check:", db.check())
    print("Size before compact:", db.size())
    db.compact()
    print("Size after compact:", db.size())
    print("After compaction:")
    for key, value in db.items():
        print(" ", key, "=>", value)
    reopened = TinyDB("students.tdb")
    print("After reopen student:101 =", reopened.get("student:101"))
    print("After reopen student:102 =", reopened.get("student:102"))


if __name__ == "__main__":
    demo()
