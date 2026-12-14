#pragma once

// Switch between the custom preprocessor implementation and one provided by the system
#define USE_SYSTEM_PREPROCESSOR 0

// Maximum peek size of the parser; it matches the size of token buffers
#define PARSER_LOOKAHEAD 4

// Enable register coalescation as an assembly optimization step
#define REGISTER_COALESCATION 1
