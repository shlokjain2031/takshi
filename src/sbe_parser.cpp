//
// Created by Shlok Jain on 09/06/25.
//

#include "../include/sbe_parser.h"
#include "spot_stream/MessageHeader.h"
#include "spot_stream/BestBidAskStreamEvent.h"
#include "spot_stream/TradesStreamEvent.h"
#include <iostream>

namespace takshi {

// Helper to parse the header
spot_stream::MessageHeader SBEParser::parseMessageHeader(const uint8_t* buffer, size_t length) {
    char* mutableData = const_cast<char*>(reinterpret_cast<const char*>(buffer));
    spot_stream::MessageHeader header;
    if (length < spot_stream::MessageHeader::encodedLength()) {
        std::cerr << "[Error] Message too short for header: " << length << " bytes" << std::endl;
        return {}; // Or a sentinel/empty header.
    }
    header.wrap(mutableData, 0, 0, length);
    return header;
}

void SBEParser::parseBinaryFrame(const uint8_t* buffer, size_t length) {
    auto header = parseMessageHeader(buffer, length);
    std::uint16_t blockLength = header.blockLength();
    const std::uint16_t templateId = header.templateId();
    std::uint16_t version = header.version();

    std::cout << "[Info] SBE Header: templateId=" << templateId
              << ", blockLength=" << blockLength
              << ", version=" << version << std::endl;

    char* payloadData = const_cast<char*>(reinterpret_cast<const char*>(buffer)) +
                         spot_stream::MessageHeader::encodedLength();
    size_t payloadLength = length - spot_stream::MessageHeader::encodedLength();
    if (payloadLength < blockLength) {
        std::cerr << "[Error] Payload too short for block: payloadLength="
                  << payloadLength << " blockLength=" << blockLength << std::endl;
        return;
    }

    try {
        switch (templateId) {
            case 10000: { // TradesStreamEvent
                spot_stream::TradesStreamEvent event;
                event.wrapForDecode(payloadData, 0, blockLength, version, payloadLength);

                auto& tradesGroup = event.trades();
                std::cout << "Trade Count: " << tradesGroup.count() << std::endl;
                break;
            }
            case 10001: { // BestBidAskStreamEvent
                spot_stream::BestBidAskStreamEvent event;
                event.wrapForDecode(payloadData, 0, blockLength, version, payloadLength);

                auto bidPrice = event.bidPrice();
                auto bidQty = event.bidQty();
                auto askPrice = event.askPrice();
                auto askQty = event.askQty();
                auto symbol = event.getSymbolAsString();

                std::cout << "[Info] BestBidAskStreamEvent:"
                          << " symbol=" << symbol
                          << ", bidPrice=" << bidPrice
                          << ", bidQty=" << bidQty
                          << ", askPrice=" << askPrice
                          << ", askQty=" << askQty
                          << std::endl;
                break;
            }
            case 10002: { // DepthSnapshotStreamEvent
                std::cout << "[Info] DepthSnapshotStreamEvent:" << std::endl;
                break;;
            }
            case 10003: { // DepthDiffStreamEvent
                std::cout << "[Info] DepthDiffStreamEvent:" << std::endl;
                break;
            }
            default:
                std::cout << "[Warning] Unknown templateId=" << templateId << std::endl;
            break;
        }
    } catch (const std::exception& e) {
        std::cerr << "[Error] Parsing error: " << e.what() << std::endl;
    }
}

} // namespace takshi