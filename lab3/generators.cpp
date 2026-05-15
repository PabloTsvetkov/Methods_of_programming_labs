#include "generators.h"

#include <cstdint>
#include <string>

using namespace std;

namespace
{

// --- Состояние LCG (модификация: XOR с предыдущим значением для лучшего перемешивания) ---
static uint64_t g_lcgState = 1;

static void seedLcg(uint64_t seed)
{
    g_lcgState = (seed == 0) ? 1ULL : seed;
}

// Классические параметры glibc-подобного LCG, модуль 2^31
static uint32_t nextLcgRaw()
{
    const uint64_t a = 1103515245ULL;
    const uint64_t c = 12345ULL;
    const uint64_t m = 2147483648ULL; // 2^31
    g_lcgState = (a * g_lcgState + c) % m;
    uint32_t x = static_cast<uint32_t>(g_lcgState & 0x7fffffffu);
    return x;
}

static uint32_t nextLcgModified()
{
    uint32_t a = nextLcgRaw();
    uint32_t b = nextLcgRaw();
    return a ^ (b << 16 | (b >> 16));
}

// --- Квадратичный конгруэнтный: x_{n+1} = (a*x_n^2 + b*x_n + c) mod m ---
static uint64_t g_quadState = 1;

static void seedQuad(uint64_t seed)
{
    g_quadState = (seed == 0) ? 1ULL : (seed % 900000000ULL + 1ULL);
}

// (a*b) mod m без переполнения 64 бит
static uint64_t mulMod(uint64_t a, uint64_t b, uint64_t m)
{
    uint64_t res = 0;
    a %= m;
    b %= m;
    while (b != 0)
    {
        if (b & 1ULL)
            res = (res + a) % m;
        a = (a * 2ULL) % m;
        b >>= 1ULL;
    }
    return res;
}

static uint32_t nextQuadratic()
{
    const uint64_t m = 2147483647ULL; // 2^31-1
    const uint64_t a = 12345ULL;
    const uint64_t b = 6789ULL;
    const uint64_t c = 101112ULL;
    uint64_t x = g_quadState % m;
    const uint64_t x2 = mulMod(x, x, m);
    uint64_t t = mulMod(a, x2, m);
    t = (t + mulMod(b, x, m)) % m;
    t = (t + c) % m;
    g_quadState = t;
    return static_cast<uint32_t>(t);
}

// --- MWC по Марсалье: z = a*(z&65535) + (z>>16), длинный период ---
static uint32_t g_mwcZ = 2463534242u;

static void seedMwc(uint64_t seed)
{
    g_mwcZ = static_cast<uint32_t>(seed ^ (seed >> 32));
    if (g_mwcZ == 0)
        g_mwcZ = 2463534242u;
}

static uint32_t nextMwc()
{
    const uint32_t a = 36978u;
    g_mwcZ = a * (g_mwcZ & 65535u) + (g_mwcZ >> 16);
    return g_mwcZ;
}

static uint32_t toRange(uint32_t raw, int rangeMin, int rangeMax)
{
    const uint64_t span = static_cast<uint64_t>(rangeMax) - rangeMin + 1;
    uint64_t v = static_cast<uint64_t>(raw);
    v = (v * span) >> 32;
    return static_cast<uint32_t>(rangeMin + static_cast<int>(v));
}

} // namespace

string generatorName(GeneratorId id)
{
    switch (id)
    {
    case GEN_LCG_MODIFIED:
        return "LCG_modified_XOR";
    case GEN_QUADRATIC:
        return "Quadratic_congruential";
    case GEN_MWC:
        return "MWC_custom";
    default:
        return "Unknown";
    }
}

void generateSample(GeneratorId id, int sampleId, int n, int rangeMin, int rangeMax,
                    vector<uint32_t> &out)
{
    out.clear();
    out.reserve(static_cast<size_t>(n));
    const uint64_t base = 1000003ULL * static_cast<uint64_t>(sampleId + 1)
                          + 7919ULL * static_cast<uint64_t>(id);

    switch (id)
    {
    case GEN_LCG_MODIFIED:
        seedLcg(base ^ 0x9E3779B97F4A7C15ULL);
        for (int i = 0; i < n; ++i)
            out.push_back(toRange(nextLcgModified(), rangeMin, rangeMax));
        break;
    case GEN_QUADRATIC:
        seedQuad(base);
        for (int i = 0; i < n; ++i)
            out.push_back(toRange(nextQuadratic(), rangeMin, rangeMax));
        break;
    case GEN_MWC:
        seedMwc(base);
        for (int i = 0; i < n; ++i)
            out.push_back(toRange(nextMwc(), rangeMin, rangeMax));
        break;
    default:
        break;
    }
}

void generateLongStream(GeneratorId id, uint64_t seed, int count, vector<uint32_t> &out)
{
    out.clear();
    out.reserve(static_cast<size_t>(count));
    switch (id)
    {
    case GEN_LCG_MODIFIED:
        seedLcg(seed);
        for (int i = 0; i < count; ++i)
            out.push_back(nextLcgModified());
        break;
    case GEN_QUADRATIC:
        seedQuad(seed);
        for (int i = 0; i < count; ++i)
            out.push_back(nextQuadratic());
        break;
    case GEN_MWC:
        seedMwc(seed);
        for (int i = 0; i < count; ++i)
            out.push_back(nextMwc());
        break;
    default:
        break;
    }
}
