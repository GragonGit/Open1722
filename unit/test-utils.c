/*
 * Copyright (c) 2026, COVESA
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 *    * Redistributions of source code must retain the above copyright notice,
 *      this list of conditions and the following disclaimer.
 *    * Redistributions in binary form must reproduce the above copyright
 *      notice, this list of conditions and the following disclaimer in the
 *      documentation and/or other materials provided with the distribution.
 *    * Neither the name of COVESA nor the names of its contributors may be
 *      used to endorse or promote products derived from this software without
 *      specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#if defined(__cplusplus)
extern "C" {
#include <cmocka.h>
}
#else
#include <cmocka.h>
#endif
#include <string.h>

#include "avtp/Utils.h"
#include "avtp/CommonStreamHeader.h"

static void Test_StreamId_Create(void **state)
{
    (void)state;
    const uint8_t mac[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};

    assert_int_equal(Avtp_StreamId_Create(mac, 0x0001), 0x0011223344550001ULL);
}

static void Test_StreamId_Create_Limits(void **state)
{
    (void)state;
    const uint8_t zeroMac[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const uint8_t fullMac[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    const uint8_t mac[6] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};

    assert_int_equal(Avtp_StreamId_Create(zeroMac, 0x0000), 0x0000000000000000ULL);
    assert_int_equal(Avtp_StreamId_Create(zeroMac, 0xFFFF), 0x000000000000FFFFULL);
    assert_int_equal(Avtp_StreamId_Create(fullMac, 0x0000), 0xFFFFFFFFFFFF0000ULL);
    assert_int_equal(Avtp_StreamId_Create(fullMac, 0xFFFF), 0xFFFFFFFFFFFFFFFFULL);
    assert_int_equal(Avtp_StreamId_Create(mac, 0x0001), 0xAABBCCDDEEFF0001ULL);
}

static void Test_StreamId_Create_WireOrder(void **state)
{
    (void)state;
    const uint8_t mac[6] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
    const uint8_t expected[8] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x12, 0x34};
    uint8_t pdu[AVTPDU_CSH_LEN_V0];
    Avtp_CommonStreamHeader_t *csh = (Avtp_CommonStreamHeader_t *)pdu;

    memset(pdu, 0, sizeof(pdu));
    Avtp_CommonStreamHeader_SetStreamId(csh, Avtp_StreamId_Create(mac, 0x1234));

    // stream_id starts at byte 4, MAC address first
    assert_memory_equal(pdu + 4, expected, sizeof(expected));
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(Test_StreamId_Create),
        cmocka_unit_test(Test_StreamId_Create_Limits),
        cmocka_unit_test(Test_StreamId_Create_WireOrder),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
