//
// Created by msullivan on 2/14/26.
//

#pragma once
#include <string>

class IEngineObject
{
protected:
    const std::string m_ID {};
    const std::string m_Version {};
public:
    explicit IEngineObject(std::string id, std::string version) : m_ID(std::move(id)), m_Version(std::move(version)) {}
    virtual ~IEngineObject() = 0;
};