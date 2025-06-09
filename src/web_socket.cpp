//
// Created by Shlok Jain on 09/06/25.
//

#include <libwebsockets.h>
#include <cstring>
#include <iostream>

#include "config.h"
#include "../include/sbe_parser.h"

// Binance connection details
const char *BINANCE_HOST = "stream-sbe.binance.com";
constexpr int BINANCE_PORT = 9443;
const char *BINANCE_PATH = "/ws/BTCUSDT@depth";

// Replace with your actual API Key
std::string API_KEY = get_api_key();

static takshi::SBEParser parser;

// libwebsockets callback
static int binance_callback(struct lws *wsi, enum lws_callback_reasons reason,
                            void *user, void *in, size_t len) {
    switch (reason) {

        case LWS_CALLBACK_CLIENT_ESTABLISHED:
            std::cout << "[Info] Connected to Binance SBE stream!" << std::endl;
            break;

        case LWS_CALLBACK_CLIENT_WRITEABLE: {
            std::cout << "[Info] Socket is writeable, sending JSON subscription..." << std::endl;

            // Your subscription message
            const char *json_msg = R"({
                "method": "SUBSCRIBE",
                "params": ["btcusdt@trade"],
                "id": 1
            })";

            size_t len = strlen(json_msg);
            size_t msg_size = LWS_PRE + len; // LWS_PRE required padding
            unsigned char *buf = new unsigned char[msg_size];
            memset(buf, 0, msg_size);

            // Copy payload after the LWS_PRE reserved space
            memcpy(&buf[LWS_PRE], json_msg, len);

            // Send
            int bytes_written = lws_write(wsi, &buf[LWS_PRE], len, LWS_WRITE_TEXT);
            if (bytes_written < len) {
                std::cerr << "[Error] Partial write! Sent " << bytes_written << " bytes." << std::endl;
            }
            else {
                std::cout << "[Info] Subscription JSON sent successfully!" << std::endl;
            }

            delete[] buf;

            break;
        }


        case LWS_CALLBACK_CLIENT_RECEIVE:
            {
                if (lws_frame_is_binary(wsi)) {
                    const uint8_t* data = static_cast<const uint8_t*>(in);
                    parser.parseBinaryFrame(data, len);
                }
                else {
                    std::string jsonMessage(reinterpret_cast<const char*>(in), len);
                    std::cout << "[Info] Received JSON message: " << jsonMessage << std::endl;
                }
            }
            break;

        case LWS_CALLBACK_CLIENT_CONNECTION_ERROR:
            std::cerr << "[Error] Connection error!" << std::endl;
            break;

        case LWS_CALLBACK_CLIENT_CLOSED:
            std::cout << "[Info] Connection closed." << std::endl;
            break;

        case LWS_CALLBACK_CLIENT_APPEND_HANDSHAKE_HEADER:
            // Add custom headers during handshake
            {
                unsigned char **p = (unsigned char **)in;
                unsigned char *end = (*p) + len;

                // Add Accept header
                if (lws_add_http_header_by_name(wsi,
                        (const unsigned char *)"Accept:",
                        (const unsigned char *)"application/sbe",
                        strlen("application/sbe"),
                        p, end)) {
                    std::cerr << "[Error] Failed to add Accept header!" << std::endl;
                    return -1;
                }
                std::cout << "[Info] Accept header added." << std::endl;

                // Add X-MBX-SBE header
                if (lws_add_http_header_by_name(wsi,
                        (const unsigned char *)"X-MBX-SBE:",
                        (const unsigned char *)"1:0",
                        strlen("1:0"),
                        p, end)) {
                    std::cerr << "[Error] Failed to add X-MBX-SBE header!" << std::endl;
                    return -1;
                }
                std::cout << "[Info] X-MBX-SBE header added." << std::endl;

                // Add X-MBX-APIKEY header
                if (lws_add_http_header_by_name(wsi,
                        (const unsigned char *)"X-MBX-APIKEY:",
                        (const unsigned char *)API_KEY.c_str(),
                        strlen(API_KEY.c_str()),
                        p, end)) {
                    std::cerr << "[Error] Failed to add X-MBX-APIKEY header!" << std::endl;
                    return -1;
                }
                std::cout << "[Info] X-MBX-APIKEY header added." << std::endl;


            }
            break;

        default:
            break;
    }
    return 0;
}

// Protocols
static struct lws_protocols protocols[] = {
    {
        "binary",            // Protocol name
        binance_callback,    // Callback
        0,                   // Per-session data size
        409600,                // RX buffer size
    },
    { nullptr, nullptr, 0, 0 } // terminator
};

// Entry point for Binance WebSocket connection
void run_binance_client() {
    // Setup context info
    struct lws_context_creation_info info{};
    memset(&info, 0, sizeof(info));
    info.port = CONTEXT_PORT_NO_LISTEN;
    info.protocols = protocols;
    info.options = LWS_SERVER_OPTION_DO_SSL_GLOBAL_INIT;

    // Create context
    struct lws_context *context = lws_create_context(&info);
    if (!context) {
        std::cerr << "[Error] Failed to create LWS context!" << std::endl;
        return;
    }

    // Setup connection info
    struct lws_client_connect_info ccinfo{};
    ccinfo.context = context;
    ccinfo.address = BINANCE_HOST;
    ccinfo.port = BINANCE_PORT;
    ccinfo.path = BINANCE_PATH;
    ccinfo.host = BINANCE_HOST;
    ccinfo.origin = "origin";
    ccinfo.ssl_connection = LCCSCF_USE_SSL;
    ccinfo.protocol = NULL;
    // ccinfo.method = "GET";

    // Create connection
    struct lws *wsi = lws_client_connect_via_info(&ccinfo);
    if (!wsi) {
        std::cerr << "[Error] Failed to initiate connection!" << std::endl;
        lws_context_destroy(context);
        return;
    }

    // Event loop
    std::cout << "[Info] Binance connection initiated." << std::endl;
    while (lws_service(context, 1000) >= 0) {}

    lws_context_destroy(context);
}