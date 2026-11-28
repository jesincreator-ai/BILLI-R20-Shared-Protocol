#include "billi/protocol/router.hpp"
using namespace billi::protocol;
struct Echo final : IManager {
 ManagerId id() const noexcept override { return ManagerId::Language; }
 Status handle(const Message& in, Message& out) noexcept override { out=in; return Status::Ok; }
 void tick(std::uint32_t) noexcept override {}
};
int main() {
 Message m{};
 if (!valid_message(m)) return 1;
 m.header.payload_size = static_cast<std::uint16_t>(kMaxPayloadBytes+1);
 if (valid_message(m)) return 2;
 Router r; Echo e;
 if (!r.add(&e)) return 3;
 Message request{}, response{};
 request.header.destination=ManagerId::Language;
 if (r.dispatch(request,response)!=Status::Ok) return 4;
 request.header.priority=Priority::Emergency;
 if (r.dispatch(request,response)!=Status::Rejected) return 5;
 return 0;
}
