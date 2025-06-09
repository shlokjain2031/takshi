//
// Created by Shlok Jain on 09/06/25.
//

#ifndef SBE_PARSER_H
#define SBE_PARSER_H
#include <cstdint>
#include <cstddef>
#include <spot_stream/MessageHeader.h>

namespace takshi {

    class SBEParser {
    public:
        // Decodes a binary SBE frame, figures out the message type,
        // and dispatches to the right parser
        static void parseBinaryFrame(const uint8_t* buffer, size_t length);

    private:
        // Helper to decode the message header (modularized)
        static spot_stream::MessageHeader parseMessageHeader(const uint8_t* buffer, size_t length);
    };

} // namespace takshi

#endif //SBE_PARSER_H
