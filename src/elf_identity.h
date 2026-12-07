/* Cryptographic identities of the fixed original binaries and client PVFs.
 *
 * These hashes are contracts, not configuration: a build that does not match
 * is rejected instead of being patched "best effort". Keeping one definition
 * means a version bump is one edit instead of a hunt across host, controller
 * and Linux helper sources.
 *
 * tests/ keep their own literal copies on purpose: a test that reads the
 * production constant cannot detect a wrong constant.
 */
#pragma once

/* i386 game server (df_game_r) shipped with the pinned client. */
#define ELF_GAME_SHA256 "da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979"

/* DBMW / service manager builds with recorded stop profiles. */
#define ELF_DBMW_SHA256 "0979ef164615e5e3eae006fde74ca2a39a920367dae6a143847dbc0a8d49a967"
#define ELF_DBMW_ALT_SHA256 "74b3adba3c2d376547ee65c53940129bd20af9e48926be3f4facc7d729dd65e3"

/* Frida gadget build whose .text layout is handled explicitly. */
#define ELF_FRIDA_SHA256 "8ca458e422dead8081c6e25831050dcbb006794c811bc2fe471f0cb59fdcc239"

/* Auction and point services (two accepted builds). */
#define ELF_AUCTION_SHA256 "b31eafd5068b450929133365f071fc2d0dedc7a8a5b80f9c81da44ce4008290c"
#define ELF_POINT_SHA256 "0339aa6cc51f32c4b50fe9e55f3fd8b00d4b495fcad46871c59a5eda345c9256"

/* Pinned glibc 2.17 loader. */
#define ELF_LOADER_SHA256 "12d9ecb8cd7ddc7491b2726d0bc5a2a47f4364646e49da115b7c7b4548535dfd"

/* Client Script.pvf before and after the BIG5 training-room repair. */
#define CLIENT_PVF_BIG5_SHA256 "c3dde22a8b19e5deff5c498533e0830d13fec5605e81adeda9373841e6e22dec"
#define CLIENT_PVF_FIXED_SHA256 "4827c2df105878c0c34982ab01f26a7352de741fc48a6df6bf814846ae0c2b63"
