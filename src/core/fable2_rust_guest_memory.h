#pragma once

#include "fable_2_pch.h"

static_assert(REX_PHYS_HOST_OFFSET(0xDFFFFFFFu) == 0);
#if defined(_WIN32)
static_assert(REX_PHYS_HOST_OFFSET(0xE0000000u) == 0x1000u);
static_assert(REX_PHYS_HOST_OFFSET(UINT32_MAX) == 0x1000u);
#else
static_assert(REX_PHYS_HOST_OFFSET(UINT32_MAX) == 0);
#endif
