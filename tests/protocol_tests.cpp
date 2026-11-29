#include "billi/protocol/router.hpp"
using namespace billi::protocol;

struct Echo final : IManager {
  ManagerId id() const noexcept override { return ManagerId::Language; }
  Status handle(const Message& in, Message& out) noexcept override {
    out = in;
    out.header.source = id();
    out.header.destination = in.header.source;
    out.header.type = MessageType::Response;
    return Status::Ok;
  }
  void tick(std::uint32_t) noexcept override {}
};

int main() {
  Message message{};
  if (!valid_message(message)) return 1;

  Message bad = message;
  bad.header.major = static_cast<std::uint16_t>(kProtocolMajor + 1U);
  if (valid_message(bad)) return 2;
  bad = message;
  bad.header.source = static_cast<ManagerId>(0);
  if (valid_message(bad)) return 3;
  bad = message;
  bad.header.destination = static_cast<ManagerId>(9);
  if (valid_message(bad)) return 4;
  bad = message;
  bad.header.type = static_cast<MessageType>(0);
  if (valid_message(bad)) return 5;
  bad = message;
  bad.header.type = static_cast<MessageType>(9);
  if (valid_message(bad)) return 6;
  bad = message;
  bad.header.priority = static_cast<Priority>(4);
  if (valid_message(bad)) return 7;
  bad = message;
  bad.header.payload_size = static_cast<std::uint16_t>(kMaxPayloadBytes + 1U);
  if (valid_message(bad)) return 8;
  bad = message;
  bad.header.timeout_ms = 0U;
  if (valid_message(bad)) return 9;

  Router router;
  Echo echo;
  if (!router.add(&echo)) return 10;
  Message request{}, response{};
  request.header.source = ManagerId::Chief;
  request.header.destination = ManagerId::Language;
  request.header.type = MessageType::Request;
  request.header.message_id = 12U;
  request.header.correlation_id = 7U;
  if (router.dispatch(request, response) != Status::Ok) return 11;
  if (response.header.source != ManagerId::Language) return 12;
  if (response.header.destination != ManagerId::Chief) return 13;
  if (response.header.type != MessageType::Response) return 14;

  request.header.destination = ManagerId::Vision;
  if (router.dispatch(request, response) != Status::Unsupported) return 15;
  request.header.destination = ManagerId::Language;
  request.header.priority = Priority::Emergency;
  if (router.dispatch(request, response) != Status::Rejected) return 16;
  request.header.destination = ManagerId::Guardian;
  if (router.dispatch(request, response) != Status::Unsupported) return 17;
  request.header.payload_size = static_cast<std::uint16_t>(kMaxPayloadBytes + 1U);
  if (router.dispatch(request, response) != Status::Invalid) return 18;
  return 0;
}
