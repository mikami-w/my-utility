#ifndef UTILITY_TRAITS_HPP
#define UTILITY_TRAITS_HPP
#include "common.hpp"

#include <type_traits>
#include <ostream>

MKM_NAMESPACE_BEGIN

namespace traits
{
    template <typename>
    struct always_false: std::false_type {};

    // Check if T can be printed directly to ostream
    template <typename T, typename = void>
    struct is_plain_printable: std::false_type {};

    template <typename T>
    struct is_plain_printable<T, std::void_t<
        decltype(std::declval<std::ostream>() << std::declval<T>())
    >>: std::true_type {};

    template <typename T>
    inline constexpr bool is_plain_printable_v = is_plain_printable<T>::value;

    // Check if T is iterable (has .begin() and .end())
    template <typename T, typename = void>
    struct is_iterable: std::false_type {};

    template <typename T>
    struct is_iterable<T, std::void_t<
       decltype(std::begin(std::declval<T&>())),
       decltype(std::end(std::declval<T&>())),
       typename std::iterator_traits<decltype(std::begin(std::declval<T&>()))>::iterator_category,
       typename std::iterator_traits<decltype(std::end(std::declval<T&>()))>::iterator_category
   >>: std::true_type {};

    template <typename T>
    inline constexpr bool is_iterable_v = is_iterable<T>::value;

}

MKM_NAMESPACE_END

#endif //UTILITY_TRAITS_HPP
