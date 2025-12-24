#ifndef TYPES_H
#define TYPES_H

#include <cstdint>
#include <type_traits>

template <typename E>
constexpr std::uint8_t idx(E e) noexcept
{
    static_assert(std::is_enum_v<E>);
    return static_cast<std::uint8_t>(e);
}

enum class Entity : std::uint8_t
{
    Blurg = 0,
    Zurg = 1,
    UnitAttractor = 2,
    GreyHole = 3,
    Count
};
static constexpr unsigned NUM_ENTITY_TYPES =
    static_cast<unsigned>(Entity::Count);

enum class StartPositionMode : std::uint8_t
{
    Random = 0,
    Count
};

enum class AttractionKernel : std::uint8_t
{
    Naive = 0,
    Count
};

#endif // TYPES_H
