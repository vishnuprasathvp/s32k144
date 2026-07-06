/* Copyright 2019, 2023, 2025 NXP */
/* License: BSD 3-clause
   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions are met:
    1. Redistributions of source code must retain the above copyright
       notice, this list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright
       notice, this list of conditions and the following disclaimer in the
       documentation and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the
       names of its contributors may be used to endorse or promote products
       derived from this software without specific prior written permission.

   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
   AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
   IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
   ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
   LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
   CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
   SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
   INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
   CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
   ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
   POSSIBILITY OF SUCH DAMAGE.
*/

/*
 * main implementation: use this 'C' sample to create your own application
 *
 */
#include "S32K144.h"

#include <stdio.h>

static void clocks_init(void)
{
	IP_PCC->PCCn[PCC_PORTD_INDEX] |= PCC_PCCn_CGC_MASK;
	IP_PCC->PCCn[PCC_FTM0_INDEX]  |= PCC_PCCn_CGC_MASK;
}

static void gpio_init(void)
{
	IP_PORTD->PCR[0] = PORT_PCR_MUX(1u);
	IP_PTD->PDDR |= (1u << 0);
	IP_PTD->PSOR = (1u << 0);
}

static void ftm0_init(void)
{
	IP_FTM0->SC  = 0;
	IP_FTM0->CNT = 0;
	IP_FTM0->MOD = 187500u - 1u;
	IP_FTM0->SC  = FTM_SC_CLKS(1) | FTM_SC_PS(7) | FTM_SC_TOIE_MASK;
	*((volatile uint32_t *)0xE000E100 + 3U) = (1U << (104U % 32U));
}

void FTM0_Ovf_Reload_IRQHandler(void)
{
    IP_FTM0->SC &= ~FTM_SC_TOF_MASK;
    IP_PTD->PTOR = (1U << 0);
}

int main(void)
{
	clocks_init();
	gpio_init();
	ftm0_init();
}
