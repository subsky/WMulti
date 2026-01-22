#pragma once

//looking for start function below
#define START_ADDRESS_1 0x0ACDC6C //in start function just below jmp instruction 
#define START_ADDRESS_2 0x0AD3634//heapcreate
#define START_ADDRESS_3 0x0ADAAA7 //system function address(kernel32.dll etc) function below heapcreate

//looking for push    12345678h to find out adler32, the address below all are in the same function around adler32(before adler32)
//same segment code
#define INIT_ADDRESS 0x041DFA9 //first function in the same segment with adler32
#define UPDATE_ADDRESS 0x041E84D //second
#define INIT_DICT_ADDRESS 0x09F4D2B //third(the function with parameter 0x8000)
#define INIT_DICT_CALLBACK_ADDRESS 0x06942A7 //parameter before 0x8000



//session key, looking for +508h(lea     eax, [ecx+508h])
#define SESSIONKEY_ADDRESS 0x013EFA6C

//looking for hex data:2C 1F 1D, the address just before it
//or searching hex data:0x91, 0xD5, 0x9B to locate the hex data and identify the structure bias(the current value is +708h), then search the bias to find out the address(before the address, it will use the bias).
#define REDIRECT_OPCODE_ADDRESS 0x0D369A9
