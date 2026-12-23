#include <xmmintrin.h>
#include "math.h"

namespace eng
{
    f32 sqrt(f32 n)
    {
        /*

            for now the proudest function in my code i put a lot of time researching on yt and on microsoft and intel websites but it was worth it

            for anyone that is in the same problem my advice is:
            if your trying to find an intrinsics for the job you wanna do stack overflow is an amazing place but also the intel documentation
            than you need to understand other things like __m128 you can treat it like a block of contiguos memory of size 128bit just treat it like a data type
            to create it just think of the heap: (with the heap you call new) here you have different methods but the principle is using
            -1 _mm_set_ss
            notice that we have 2 s the first one indicates one FLOAT input so only 32 out of the 128bit is used
            -2 _mm_set_ps
            notice that here we have ps the first and only p means multiples float inputs 1-4 if you dont specify nothing its zero if im correct

            this code only talks about SSE (Streaming SIMD Extensions) so SIMD means single instruction multiple data.

            this is a wikipedia page that its very well documented, if you want take a look https://en.wikipedia.org/wiki/Streaming_SIMD_Extensions

            it talks about SIMD instruction set which was invented by intel in 1999 (its used by amd to hahah so you can run it on an amd cpu like me)

            SSE contains 70 new instructions which most of them are for floats which
            (what i think idk if its true at that time floating point calculation were really slow and were needed for running games and other things but its an iphotesis idk if its like this let me do some research)
            ok i did some research and i only found what i alredy know like in 1999 come out quake 3 but it didnt have pentium 3 SIMD because that technoligie was new

            ok so this SIMD where invented for many reason but 1 of the most relevant is graphics processing
            oh and from what i understood before SSE there was MMX which was for integers so it didnt became popular

            amd on august whith the launch of the new atlon xp implemeted SSE too

            intel with its pentium had 8 register (the one we used down __m128) register 0-7 so in total 1024 bits
            amd 16 register so 2048 bits but the registers  form 8-15 were only accessible in 64bit operating mode which i dont know what it means i will research in the future
            and the registers where called XMM
            in SEE there where only for floats 32 bits but SEE2 introduced 64bit double

            one things that i wanna make clear is that this SIMD are not some sort of magic they are literaly code written inside on the silicon of the cpu and are very fast they are like an asic!



        */

        __m128 input = _mm_set_ss(n);

        __m128 output = _mm_sqrt_ss(input);

        return _mm_cvtss_f32(output);
    }
}