#pragma once

typedef enum status {
    OK = 0,
    ERR = 1,
    ERR_MEM,
    ERR_NOT_FOUND,
    ERR_REL_NOT_FOUND,
    ERR_INPUT,
    ERR_DUP
} status;
