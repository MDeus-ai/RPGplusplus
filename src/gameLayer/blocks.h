#pragma once
#include <cstdint>

struct Block {
    enum {
        air = 0,
        dirt,
        newBlock,
        anotherBlockType,
        andAnotherOne,
        oneMore,
        BLOCK_COUNT,
    };
    std::uint16_t type = 0;
};