/*
 * One optional serializing step on the user VSpace switch.
 * Default is off. The step is mfence on x86 and dsb+isb on ARM.
 * It is not wbinvd and not a cache-line flush of user frames.
 */
#pragma once

#ifndef CONFIG_XPD_VSPACE_BARRIER
#define CONFIG_XPD_VSPACE_BARRIER 0
#endif

static inline void xpd_vspace_barrier(void)
{
#if CONFIG_XPD_VSPACE_BARRIER
#if defined(CONFIG_ARCH_X86) || defined(CONFIG_ARCH_X86_64)
    asm volatile("mfence" ::: "memory");
#elif defined(CONFIG_ARCH_AARCH64) || defined(CONFIG_ARCH_ARM_V8A)
    asm volatile("dsb sy" ::: "memory");
    asm volatile("isb" ::: "memory");
#endif
#endif
}
