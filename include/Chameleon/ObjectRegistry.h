//
// Created by msullivan on 2/14/26.
//

#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <utility>
#include <variant>
#include <optional>
#include <algorithm>

namespace Chameleon
{
    struct RegistrySchemaFieldValue
    {
        using Array = std::vector<RegistrySchemaFieldValue>;
        using Variant = std::variant<
            int,
            long,
            float,
            double,
            std::string,
            Array
        >;

        Variant value;

        RegistrySchemaFieldValue() = default;
        explicit RegistrySchemaFieldValue(int v) : value(v) {}
        explicit RegistrySchemaFieldValue(long v) : value(v) {}
        explicit RegistrySchemaFieldValue(float v) : value(v) {}
        explicit RegistrySchemaFieldValue(double v) : value(v) {}
        explicit RegistrySchemaFieldValue(std::string v) : value(std::move(v)) {}
        explicit RegistrySchemaFieldValue(Array v) : value(std::move(v)) {}

        template<typename T>
        [[nodiscard]] bool is() const
        {
            return std::holds_alternative<T>(value);
        }

        template<typename T>
        T& get()
        {
            return std::get<T>(value);
        }

        template<typename T>
        [[nodiscard]] const T& get() const
        {
            return std::get<T>(value);
        }
    };

    struct RegistrySchemaField
    {
        enum class Type
        {
            Int,
            Long,
            Float,
            Double,
            String,
            Array
        };

        std::string id {};
        Type type {};
        std::optional<Type> arrayElementType {};
        RegistrySchemaFieldValue defaultValue {};

        [[nodiscard]] bool validate(const RegistrySchemaFieldValue &value) const
        {
            switch (type)
            {
                case Type::Int: return value.is<int>();
                case Type::Long: return value.is<long>();
                case Type::Float: return value.is<float>();
                case Type::Double: return value.is<double>();
                case Type::String: return value.is<std::string>();
                case Type::Array:
                {
                    if (!value.is<RegistrySchemaFieldValue::Array>()) return false;
                    if (!arrayElementType.has_value()) return false; // schema error

                    const auto& arr = value.get<RegistrySchemaFieldValue::Array>();
                    return std::all_of(
                        arr.begin(),
                        arr.end(),
                        [&](const RegistrySchemaFieldValue &entry) {
                            const RegistrySchemaField elementSchema { .type = *arrayElementType };
                            return elementSchema.validate(entry);
                        }
                    );
                }
                default:
                    return false;
            }
        }
    };

    struct RegistrySchema
    {
        std::string id;
        std::unordered_map<std::string, RegistrySchemaField> fields;
    };

    struct RegistryEntry
    {
        std::string id;
        std::unordered_map<std::string, RegistrySchemaFieldValue> fields;
    };

    class Registry
    {
        RegistrySchema m_Schema {};
        std::unordered_map<std::string, RegistryEntry> m_Entries {};

    public:
        explicit Registry(RegistrySchema definition) :
            m_Schema(std::move(definition)) {}
        ~Registry() = default;

        [[nodiscard]] bool registerEntry(const RegistryEntry &entry)
        {
            // Validate each field in the entry against the schema
            for (const auto &[fieldId, value] : entry.fields)
            {
                auto it = m_Schema.fields.find(fieldId);
                if (it == m_Schema.fields.end())
                {
                    // Unknown field
                    return false;
                }

                if (const auto &schemaField = it->second; !schemaField.validate(value))
                {
                    // Value doesn't match schema type
                    return false;
                }
            }

            // Store entry
            m_Entries[entry.id] = entry;
            return true;
        }

        std::optional<RegistryEntry> getEntry(const std::string &id) const
        {
            if (const auto it = m_Entries.find(id); it != m_Entries.end())
                return it->second;
            return std::nullopt;
        }
    };
}