//
// Created by msullivan on 2/15/26.
//

#pragma once
#include <string>
#include <unordered_map>
#include <functional>
#include "Message.h"

namespace Chameleon
{
    using MessageCallback = std::function<void(
    MessageTypeHash,
    MessagePayloadLength,
    MessagePayloadData)>;

    struct MessageEntry
    {
        std::string name;
        MessageCallback handler;
    };

    class MessageRegistry
    {
        std::unordered_map<MessageTypeHash, MessageEntry> m_Map {};

    public:
        bool registerMessage(
            const MessageTypeHash hash,
            const std::string &name,
            const MessageHandler &handler)
        {
            if (m_Map.count(hash)) return false;

            m_Map[hash] = {name, handler};
            return true;
        }

        [[nodiscard]] MessageTypeHash getTypeHash(const std::string &typeName)
        {

        }

        MessageHandler *getHandler(const MessageTypeHash hash)
        {
            const auto it = m_Map.find(hash);
            return it != m_Map.end() ? &it->second.handler : nullptr;
        }

        const std::string& lookupName(const MessageTypeHash hash) const
        {
            const auto it = m_Map.find(hash);
            static std::string unknown = "<unknown>";
            return it != m_Map.end() ? it->second.name : unknown;
        }
    };
}