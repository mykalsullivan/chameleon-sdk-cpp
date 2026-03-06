//
// Created by msullivan on 2/14/26.
//

#pragma once
#include <string>
#include "Chameleon/messages/MessageRegistry.h"
#include "Chameleon/util/Hash32.h"
#include "Chameleon/core/IEngineObject.h"

namespace Chameleon
{
    struct ProcessConfig
    {

    };

    enum class ProcessState
    {
        CREATED,
        INITIALIZING,
        INITIALIZED,
        STARTING,
        RUNNING,
        STOPPING,
        STOPPED,
        DESTROYED
    };

    class BaseProcess : IEngineObject
    {
    protected:
        ProcessState m_ProcessState = ProcessState::CREATED;
        MessageCallback m_MessageCallback = nullptr;
        MessageRegistry m_MessageRegistry {};

    public:
        explicit BaseProcess(std::string id, std::string version) : IEngineObject(std::move(id), std::move(version)) {}
        ~BaseProcess() override = default;

        // ---------- LIFECYCLE ENTRY ----------
        virtual void init(const ProcessConfig &config)
        {
            if (m_ProcessState != ProcessState::CREATED) return;
            m_ProcessState = ProcessState::INITIALIZING;

            if (!preInit()) return failProcess();
            if (!initImpl(config)) return failProcess();
            if (!postInit()) return failProcess();

            m_ProcessState = ProcessState::INITIALIZED;
        }

        virtual void start() final
        {
            if (m_ProcessState != ProcessState::INITIALIZED) return;
            m_ProcessState = ProcessState::STARTING;

            if (!startImpl()) return failProcess();
            m_ProcessState = ProcessState::RUNNING;
        }

        virtual void destroy()
        {
            if (m_ProcessState == ProcessState::STOPPED) return;
            m_ProcessState = ProcessState::STOPPING;
            destroySelf();
        }

        // --- Sets the message callback so that the host can message the hosts ---
        virtual void setMessageCallback(const MessageCallback callback) final
        {
            m_MessageCallback = callback;
        }

        // --- Handles messages sent from host to hosts ---
        virtual void receiveHostMessage(const Message &message) final
        {
            if (const auto handler = m_MessageRegistry.getHandler(message.typeHash))
                handler(message.payloadLength, const_cast<MessagePayloadData>(message.payloadData));
            else
            {
                // unknown message
            }
        }

        // Leaf classes must provide their systems
        virtual bool registerServices() = 0;

    protected:
        // --- OPTIONAL POLICY HOOKS ---
        virtual bool preInit() { return true; }
        virtual bool postInit() { return true; }

        // --- REQUIRED BEHAVIOR ---
        virtual bool initImpl(const ProcessConfig &config) = 0;
        virtual bool startImpl() = 0;
        virtual void destroyImpl() = 0;

        // --- User-defined message-handling ---
        virtual void handleMessage(
		    const std::string &type,
            const std::string &data) {}

        // --- Sends a message back to the host ---
        virtual void sendProcessMessage(const Message &message) final
        {
            if (m_MessageCallback)
                m_MessageCallback(
				    message.typeHash,
				    message.payloadLength,
				    message.payloadData);
        }

    private:
        void failProcess()
        {
		    // I need a more unified way to encode messages
            sendProcessMessage(
			    hashString("hosts.fail"),
                0,
                nullptr);
            destroySelf();
        }

        // --- Called internally to clean up resources ---
        virtual void destroySelf() final
        {
            destroyImpl();
            m_ProcessState = ProcessState::STOPPED;

            if (auto callback = m_MessageCallback)
                sendProcessMessage(
				    hashString("hosts.done"),
                    0,
                    nullptr);
            m_MessageCallback = nullptr;
        }
    };
}

/*
  1. Find hosts config
  2. Build registry
  3. Fill registries
  4. Import the tick callback or whatever
  5. Build scheduler
    this.#m_Scheduler = new Scheduler(this.#m_Registry, this.#m_TickCallback);
 */
