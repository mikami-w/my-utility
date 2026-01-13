#ifndef UTILITY_MACRO_HPP
#define UTILITY_MACRO_HPP
#include "common.hpp"

MKM_NAMESPACE_BEGIN

#define IMPL_TO_STRING(x) #x
#define TO_STRING(x) IMPL_TO_STRING(x)

#define LOG_VAR(x) std::cout << "Variable " << #x << " = " << x << std::endl;

MKM_NAMESPACE_END

#endif //UTILITY_MACRO_HPP
