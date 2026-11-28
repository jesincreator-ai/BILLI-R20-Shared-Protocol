#pragma once
#include "manager.hpp"
#include <array>
namespace billi::protocol {
class Router {
 public:
  static constexpr std::size_t kManagerCount = 8;
  bool add(IManager* manager) noexcept {
    if (!manager || !valid_manager(manager->id())) return false;
    const auto index = static_cast<std::size_t>(manager->id()) - 1;
    managers_[index] = manager; return true;
  }
  Status dispatch(const Message& request, Message& response) noexcept {
    if (!valid_message(request)) return Status::Invalid;
    auto* target = managers_[static_cast<std::size_t>(request.header.destination)-1];
    if (!target) return Status::Unsupported;
    if (request.header.priority == Priority::Emergency &&
        request.header.destination != ManagerId::Guardian) return Status::Rejected;
    return target->handle(request, response);
  }
 private:
  std::array<IManager*, kManagerCount> managers_{};
};
} // namespace billi::protocol
