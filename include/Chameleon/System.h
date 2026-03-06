//
// Created by msullivan on 2/14/26.
//

#pragma once
#include "core/IEngineObject.h"
#include "Action.h"

namespace Chameleon
{
    struct SystemConfig
    {

    };

    class System : public IEngineObject
    {
        int m_TickRate {60};
        int m_Accumulator = 0;
        const std::vector<std::string> m_Dependencies {};
        const std::vector<std::string> m_AllowedAPIs {};

    public:
        explicit System(std::string id) : IEngineObject(std::move(id)) {}
        ~System() override = default;

        // --- Required runtime methods ---
        virtual void init(const SystemConfig &config) = 0;
        virtual void tick() = 0;
        virtual void destroy() = 0;

        void setTickrate(const int tickrate)
        {
            m_TickRate = tickrate;
        }
    };
}