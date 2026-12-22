
#pragma once

#include <Geode/Geode.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>

#include <string>
#include <functional>
#include <chrono>

namespace DecoAI {

class AIClient {
public:

    using Callback =
        std::function<void(bool, std::string)>;

    static void generate(
        const std::string& prompt,
        const std::string& accessToken,
        Callback callback
    ) {

        const std::string URL =
            "https://decoai-server.ferr08122003.workers.dev/generate";

        if (prompt.empty()) {
            callback(false, "Prompt is empty.");
            return;
        }

        if (accessToken.empty()) {
            callback(false, "Access token is missing.");
            return;
        }

        auto escapeJSON = [](const std::string& value) {
            std::string output;

            for (char c : value) {
                switch (c) {
                    case '"':
                        output += "\\\"";
                        break;

                    case '\\':
                        output += "\\\\";
                        break;

                    case '\n':
                        output += "\\n";
                        break;

                    case '\r':
                        output += "\\r";
                        break;

                    case '\t':
                        output += "\\t";
                        break;

                    default:
                        output += c;
                        break;
                }
            }

            return output;
        };

        std::string body =
            "{\"prompt\":\"" +
            escapeJSON(prompt) +
            "\"}";

        auto request = geode::web::WebRequest();

        request.header(
            "Content-Type",
            "application/json"
        );

        request.header(
            "X-DecoAI-Token",
            accessToken
        );

        request.bodyString(body);

        request.timeout(
            std::chrono::seconds(60)
        );

        geode::async::spawn(
            request.post(URL),

            [callback](geode::web::WebResponse response) {

                std::string responseBody =
                    response.string().unwrapOr(
                        "Could not read server response."
                    );

                if (!response.ok()) {
                    callback(
                        false,
                        responseBody
                    );

                    return;
                }

                callback(
                    true,
                    responseBody
                );
            }
        );
    }
};

}
