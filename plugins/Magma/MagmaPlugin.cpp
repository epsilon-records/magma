// Magma — plugin entry point. License: MITNC-1.0.
#if defined(__FINITE_MATH_ONLY__) && __FINITE_MATH_ONLY__
# error "Build with -fno-finite-math-only (see the Makefile): the engine's NaN checks are compiled out without it"
#endif
#include "MagmaPlugin.hpp"

START_NAMESPACE_DISTRHO

Plugin* createPlugin() { return new MagmaPlugin(); }

END_NAMESPACE_DISTRHO
