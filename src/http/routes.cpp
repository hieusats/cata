#include "cata/frames.hpp"

#include <charconv>
#include <ctime>
#include <string>
#include <string_view>
#include <utility>

namespace cata::http {
namespace {
using Text = std::string_view;
constexpr Text model = "cata-synthetic";
constexpr Text alias = "synthetic";

bool matches(Text encoded, Text id) {
    for (char expected : id) {
        if (encoded.empty()) return false;
        if (encoded.front() == '%') {
            if (encoded.size() < 3) return false;
            unsigned value;
            const auto end = encoded.data() + 3;
            const auto result = std::from_chars(encoded.data() + 1, end, value, 16);
            if (result.ec != std::errc{} || result.ptr != end || value != static_cast<unsigned>(expected)) return false;
            encoded.remove_prefix(3);
        } else {
            if (encoded.front() != expected) return false;
            encoded.remove_prefix(1);
        }
    }
    return encoded.empty();
}
}

std::pair<unsigned, std::string> discover(Text path, const worker::Ready& ready, std::time_t created) {
    const auto context = std::to_string(ready.context);
    if (path == "/health" || path == "/api/health") {
        return {200, R"({"status":"ok","ready":true,"loaded":true,"service":"strata","model":")" +
                     std::string(model) + R"(","family":"inkling","images":false,"image_generation":false,)"
                     R"("api_key":false,"max_context":)" + context + "}"};
    }
    if (path.starts_with("/v1/")) path.remove_prefix(3);
    if (path != "/models" && !path.starts_with("/models/")) return {404, R"({"error":"not_found"})"};

    const auto item = [&](Text id) {
        const auto output = std::to_string(ready.context - 1);
        std::string json = R"({"id":")" + std::string(id) + R"(","object":"model","created":)" +
            std::to_string(created) + R"(,"owned_by":"strata","status":{"value":"loaded"},"max_model_len":)" +
            context + R"(,"context_length":)" + context + R"(,"max_context_length":)" + context +
            R"(,"limit":{"context":)" + context + R"(,"output":)" + output + R"(},"meta":{"n_ctx":)" +
            context + R"(,"llamaswap":{"max_output_tokens":)" + output +
            R"(}},"architecture":{"input_modalities":["text"],"output_modalities":["text"]},"aliases":[")" +
            std::string(alias) + "\"]";
        if (id == alias) json += R"(,"alias_of":")" + std::string(model) + "\"";
        return json + "}";
    };
    if (path == "/models") return {200, R"({"object":"list","data":[)" + item(model) + "," + item(alias) + "]}"};
    const Text name = path.substr(sizeof("/models/") - 1);
    for (Text id : {model, alias}) {
        if (matches(name, id)) return {200, item(id)};
    }
    return {404, R"({"error":{"message":"The model does not exist","type":"invalid_request_error","param":"model","code":"model_not_found"}})"};
}
}
