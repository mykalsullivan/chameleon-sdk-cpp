//
// Created by msullivan on 2/15/26.
//

#pragma once
#include "xxhash.h"
#include <string>

class Hash32
{
    const uint32_t m_Seed = 0;

public:
    explicit Hash32(const uint32_t seed = 0) : m_Seed(seed) {}

    [[nodiscard]] uint32_t operator()(const std::string &data) const
    {
        return XXH32(data.data(), data.size(), m_Seed);
    }

    [[nodiscard]] uint32_t operator()(const uint8_t *data, const uint32_t len) const
    {
        return XXH32(data, len, m_Seed);
    }
};