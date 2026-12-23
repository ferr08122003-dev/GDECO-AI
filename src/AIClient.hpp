
#pragma once

#include <Geode/Geode.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include <matjson.hpp>

#include <string>
#include <functional>

namespace DecoAI {

class AIClient {
public:

    using Callback = std::function<void(bool, std::string)>;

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
                    case '"': output += "\\\""; break;
                    case '\\': output += "\\\\"; break;
                    case '\n': output += "\\n"; break;
                    case '\r': output += "\\r"; break;
                    case '\t': output += "\\t"; break;
                    default: output += c; break;
                }
            }

            return output;
        };

        std::string body =
            "{\"prompt\":\"" + escapeJSON(prompt) + "\"}";

        geode::utils::web::WebRequest request;

        request.header("Content-Type", "application/json");
        request.header("X-DecoAI-Token", accessToken);
        request.bodyString(body);
        request.timeout(asp::Duration::fromSecs(60));

        geode::async::spawn(
            request.post(URL),

            [callback](geode::utils::web::WebResponse response) {

                std::string responseBody =
                    response.string().unwrapOr(
                        "Could not read server response."
                    );

                if (!response.ok()) {
                    callback(false, responseBody);
                    return;
                }

                // Parsear respuesta JSON.

                auto parsed = matjson::parse(responseBody);

                if (!parsed) {
                    callback(
                        false,
                        "Invalid JSON response: " +
                        std::string(parsed.unwrapErr())
                    );
                    return;
                }

                auto data = parsed.unwrap();

                if (!data.isObject()) {
                    callback(false, "Server response is not an object.");
                    return;
                }

                // Comprobar éxito del servidor.

                if (!data["success"].asBool().unwrapOr(false)) {
                    callback(
                        false,
                        data["error"].asString().unwrapOr(
                            "Server generation failed."
                        )
                    );
                    return;
                }

                // Comprobar lista de objetos.

                auto objectsResult =
                    data["objects"].asArray();

                if (!objectsResult) {
                    callback(
                        false,
                        "JSON does not contain a valid objects array."
                    );
                    return;
                }

                auto objects = objectsResult.unwrap();

                if (objects.empty()) {
                    callback(false, "Decoration contains no objects.");
                    return;
                }

                // Confirmar que todos sean objetos JSON.

                for (const auto& object : objects) {

                    if (!object.isObject()) {
                        callback(
                            false,
                            "Invalid decoration object in JSON."
                        );
                        return;
                    }

                    if (
                        !object.contains("type") ||
                        !object.contains("x") ||
                        !object.contains("y") ||
                        !object.contains("scale") ||
                        !object.contains("rotation") ||
                        !object.contains("color")
                    ) {
                        callback(
                            false,
                            "Decoration object has missing properties."
                        );
                        return;
                    }
                }

                // Devolver JSON organizado.

                callback(true, data.dump(2));
            }
        );
    }
};

}
