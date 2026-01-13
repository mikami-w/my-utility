#ifndef UTILITY_COMPILE_TIME_UTILITY_HPP
#define UTILITY_COMPILE_TIME_UTILITY_HPP

#include "common.hpp"

MKM_NAMESPACE_BEGIN

/**
 * @brief 强制在编译期对表达式进行求值 (C++17)。
 *
 * 这是一个辅助模板，利用非类型模板参数 (NTTP) 必须在编译期确定的特性，
 * 强制编译器立即计算 `Value`。如果表达式无法在编译期求值，将导致编译错误。
 * 在 C++17 环境下，它是替代 C++20 `consteval` 的最佳方案。
 *
 * @tparam Value 需要计算的表达式或值。
 *
 * @note 此工具会发生类型退化 (Type Decay)：
 * 1. 引用会被丢弃 (按值传递)。
 * 2. 顶层 const 会被推导过程忽略 (但结果变量本身是 constexpr 的)。
 *
 * @code
 * // 用法示例:
 * constexpr int x = compile_time_v<my_function()>; // 如果 my_function 不在编译期运行则报错
 * @endcode
 */
template <auto Value>
constexpr auto compile_time_v = Value;

MKM_NAMESPACE_END

#endif //UTILITY_COMPILE_TIME_UTILITY_HPP