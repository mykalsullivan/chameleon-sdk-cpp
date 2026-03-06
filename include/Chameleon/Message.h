//
// Created by msullivan on 3/2/26.
//

#pragma once
#include <string>
#include "Hash32.h"

namespace Chameleon
{
    using MessageTypeHash = uint32_t;
    using MessagePayloadLength = uint32_t;
    using MessagePayloadDataType = uint8_t;
    using MessagePayloadData = const MessagePayloadDataType *;

    struct Message
    {
        MessageTypeHash typeHash {};
        MessagePayloadLength payloadLength {};
        MessagePayloadData payloadData {};

        static Message buildMessage(const std::string &type, const std::string &payload)
        {
            constexpr MessageTypeHash typeHash {};
            constexpr MessagePayloadLength payloadLength {};
            constexpr MessagePayloadData payloadData {};
            return {typeHash, payloadLength, payloadData};
        }
    };
}