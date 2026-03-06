//
// Created by msullivan on 3/2/26.
//

#pragma once
#include <vector>
#include "../../../../projects/Engine/Modules/Messages/Message.h"

namespace Chameleon
{
    class ISerializer
    {
    public:
        virtual std::vector<MessagePayloadDataType> serialize(const Message &message) = 0;
        virtual Message deserialize(MessagePayloadData, MessagePayloadLength) = 0;
        virtual ~ISerializer() = default;
    };
}