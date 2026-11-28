#include "billi/protocol/router.hpp"
#include <cassert>
using namespace billi::protocol;
struct Echo final : IManager {
 ManagerId id() const noexcept override { return ManagerId::Language; }
 Status handle(const Message& in, Message& out) noexcept override { out=in; return Status::Ok; }
 void tick(std::uint32_t) noexcept override {}
};
int main() {
 Message m{}; assert(valid_message(m));
 m.header.payload_size = static_cast<std::uint16_t>(kMaxPayloadBytes+1);
 assert(!valid_message(m));
 Router r; Echo e; assert(r.add(&e));
 Message request{}, response{};
 request.header.destination=ManagerId::Language;
 assert(r.dispatch(request,response)==Status::Ok);
 request.header.priority=Priority::Emergency;
 assert(r.dispatch(request,response)==Status::Rejected);
}
