#pragma once

#include "Result.hpp"
#include "Types.hpp"

#include <string_view>
#include <vector>

namespace nexus::core {

class IDeviceRepository {
public:
    virtual ~IDeviceRepository() = default;
    virtual Result<void> save(const Device& device) = 0;
    virtual Result<Device> findById(std::string_view id) const = 0;
    virtual std::vector<Device> getAll() const = 0;
};

}