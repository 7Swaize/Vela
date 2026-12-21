#ifndef VELA_TYPING_H
#define VELA_TYPING_H

#include <concepts>
#include <cstdint>
#include <type_traits>

// clang-format off

namespace vela::shared {
    template <typename T, typename... Ts>
    concept OneOf = (std::same_as<T, Ts> || ...);

    template <typename T>
    concept FixedUnsignedInteger =
        OneOf<std::remove_cvref_t<T>, uint8_t, uint16_t, uint32_t, uint64_t>;

    template <typename T>
    concept ConcreteClass = std::is_class_v<T> && !std::is_abstract_v<T>;

    template <typename T>
    concept ConcreteClassLike =
        std::is_class_v<std::remove_cvref_t<T>> &&
        !std::is_abstract_v<std::remove_cvref_t<T>>;
} // namespace vela::shared

// clang-format on

#endif // VELA_TYPING_H
