//
// Created by msullivan on 3/2/26.
//

#pragma once
#include <unordered_map>
#include <memory>
#include "Serializer.h"

namespace Chameleon
{
    class SerializerRegistry
    {
        std::unordered_map<MessageTypeHash, std::shared_ptr<ISerializer>> m_Serializers {};

    public:
        void registerSerializer(
            const MessageTypeHash &typeHash,
            const std::shared_ptr<ISerializer> &serializer)
        {
            m_Serializers[typeHash] = serializer;
        }

        [[nodiscard]] std::shared_ptr<ISerializer> getSerializer(const MessageTypeHash &typeHash)
        {
            return m_Serializers[typeHash];
        }
    };
}