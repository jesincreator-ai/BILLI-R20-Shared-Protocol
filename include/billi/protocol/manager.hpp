#pragma once
#include "message.hpp"
namespace billi::protocol {
class IManager {
 public:
  virtual ~IManager() = default;
  virtual ManagerId id() const noexcept = 0;
  virtual Status handle(const Message& request, Message& response) noexcept = 0;
  virtual void tick(std::uint32_t now_ms) noexcept = 0;
};
} // namespace billi::protocol
