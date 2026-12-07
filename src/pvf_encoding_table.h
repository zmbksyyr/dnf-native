/* Shared data for the GBK/Big5 detection heuristic.
 *
 * Two independent decoders use the same sample text, scores and margin:
 *   src/runtime/pvf.c          - C host, decodes game script strings
 *   src/controller/auction_pvf.h - C++ controller, builds the auction index
 * They cannot share a translation unit (different toolchains and runtimes),
 * so only the *data* lives here; each decoder keeps its own loop.
 *
 * Changing a value changes charset selection in both products at once.
 * tests/test_pvf_templates.py and the auction catalog test cover the outcomes.
 */
#pragma once

#define PVF_ENC_CP_GBK         936
#define PVF_ENC_CP_BIG5        950
#define PVF_ENC_WORD_SCORE     8
#define PVF_ENC_PRIVATE_SCORE  (-4)
#define PVF_ENC_MIN_MARGIN     16

/* A small, independently chosen language sample; no reference byte tables. */
#define PVF_ENC_COMMON_SAMPLE \
    L"的一是不在人有我和这這为為个個中来來上大们們到说說时時要会會对對能以地得可也就出子生自年过過于於着著下"
