#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

// ─── representative structs ─────────────────────────────────────────────────
// Pointer variants model object layouts with raw pointers or shared-owner
// halves; used for heap-allocated objects.
// Compact variants replace every void* with uint64_t — same byte layout, no
// pointer semantics — used for contiguous array benchmarks.

// ── 64B / 1 CL ──────────────────────────────────────────────────────────────

struct alignas(64) FullTiny {
    void*    _ctx;      // 8
    uint64_t _handle0;  // 8
    void*    _sp0[2];   // 16
    void*    _sp1[2];   // 16
    void*    _sp2[2];   // 16
};
static_assert(sizeof(FullTiny) == 64, "");

struct CompactTiny {
    uint64_t _ctx;      // 8
    uint64_t _handle0;  // 8
    uint64_t _sp0;      // 8
    uint64_t _sp1;      // 8
    uint64_t _sp2;      // 8
};
static_assert(sizeof(CompactTiny) == 40, "");

inline uint64_t consume(const FullTiny* v) {
    return reinterpret_cast<uint64_t>(v->_ctx) ^ v->_handle0
         ^ reinterpret_cast<uint64_t>(v->_sp0[0])
         ^ reinterpret_cast<uint64_t>(v->_sp1[0])
         ^ reinterpret_cast<uint64_t>(v->_sp2[0]);
}
inline uint64_t consume(const CompactTiny& v) {
    return v._ctx ^ v._handle0 ^ v._sp0 ^ v._sp1 ^ v._sp2;
}

// ── 128B / 2 CLs ────────────────────────────────────────────────────────────

struct alignas(64) FullSmall {
    // CL0
    void*    _ctx;      // 8
    void*    _sp0[2];   // 16
    void*    _sp1[2];   // 16
    uint64_t _handle0;  // 8
    uint64_t _usage;    // 8
    uint64_t _size;     // 8
    // CL1
    uint64_t _handle1;  // 8
    void*    _sp2[2];   // 16
    uint64_t _hash;     // 8
    size_t   _serial;   // 8
    uint32_t _fmt;      // 4
    uint32_t _layout;   // 4
    int      _bits;     // 4
    bool     _init;     // 1
    bool     _flag;     // 1
    uint8_t  _pad[2];   // 2
    uint32_t _flags;    // 4
    uint32_t _state;    // 4
};
static_assert(sizeof(FullSmall) == 128, "");

struct CompactSmall {
    uint64_t _ctx;
    uint64_t _handle0;
    uint64_t _usage;
    uint64_t _size;
    uint64_t _handle1;
    uint64_t _hash;
    uint64_t _serial;
};
static_assert(sizeof(CompactSmall) == 56, "");

inline uint64_t consume(const FullSmall* v) {
    return reinterpret_cast<uint64_t>(v->_ctx) ^ v->_handle0 ^ v->_usage ^ v->_size
         ^ v->_handle1 ^ v->_hash ^ v->_serial;
}
inline uint64_t consume(const CompactSmall& v) {
    return v._ctx ^ v._handle0 ^ v._usage ^ v._size
         ^ v._handle1 ^ v._hash ^ v._serial;
}

// ── 256B / 4 CLs ────────────────────────────────────────────────────────────

struct alignas(64) FullMedium {
    // CL0
    void*    _ctx;       // 8
    void*    _sp0[2];    // 16
    void*    _sp1[2];    // 16
    void*    _sp2[2];    // 16
    uint64_t _handle0;   // 8
    // CL1
    uint64_t _handle1;   // 8
    uint64_t _handle2;   // 8
    uint32_t _ad[8];     // 32
    uint64_t _usage;     // 8
    uint32_t _fmt0;      // 4
    uint32_t _fmt1;      // 4
    // CL2
    uint64_t _di_sampler; // 8
    uint64_t _di_view;    // 8
    uint32_t _di_layout;  // 4
    uint32_t _layout1;    // 4
    int      _bits;       // 4
    bool     _init;       // 1
    bool     _is_surf;    // 1
    uint8_t  _pad[2];     // 2
    uint64_t _hash;       // 8
    size_t   _serial;     // 8
    uint64_t _version;    // 8
    uint64_t _extra0;     // 8
    // CL3
    uint64_t _svar[8];    // 64
};
static_assert(sizeof(FullMedium) == 256, "");

struct CompactMedium {
    uint64_t _ctx;
    uint64_t _handle0;
    uint64_t _handle1;
    uint64_t _usage;
    uint64_t _di_sampler;
    uint64_t _hash;
    uint64_t _version;
    uint64_t _svar0;
    uint64_t _svar4;
    uint32_t _ad0;
};
static_assert(sizeof(CompactMedium) == 80, "");

inline uint64_t consume(const FullMedium* v) {
    return reinterpret_cast<uint64_t>(v->_ctx) ^ v->_handle0
         ^ v->_handle1 ^ v->_usage ^ (uint64_t)v->_ad[0]
         ^ v->_di_sampler ^ v->_hash ^ v->_version
         ^ v->_svar[0] ^ v->_svar[4];
}
inline uint64_t consume(const CompactMedium& v) {
    return v._ctx ^ v._handle0
         ^ v._handle1 ^ v._usage ^ (uint64_t)v._ad0
         ^ v._di_sampler ^ v._hash ^ v._version
         ^ v._svar0 ^ v._svar4;
}

// ── 384B / 6 CLs ────────────────────────────────────────────────────────────

struct alignas(64) FullLarge {
    // CL0
    void*    _ctx;       // 8
    void*    _sp0[2];    // 16
    uint64_t _handle0;   // 8
    uint64_t _handle1;   // 8
    void*    _sp1[2];    // 16
    uint8_t  _bools[8];  // 8
    // CL1
    void*    _sp2[2];    // 16
    void*    _sp3[2];    // 16
    void*    _sp4[2];    // 16
    void*    _sp5[2];    // 16
    // CL2
    void*    _sp6[2];    // 16
    void*    _sp7[2];    // 16
    int      _bits0;     // 4
    int      _bits1;     // 4
    uint64_t _hash0;     // 8
    uint64_t _hash1;     // 8
    uint32_t _fmt0;      // 4
    uint32_t _flags1;    // 4
    // CL3
    void*    _v0d;  size_t _v0sz;  size_t _v0c;  // 24
    void*    _v1d;  size_t _v1sz;  size_t _v1c;  // 24
    uint64_t _samp_hash;  // 8
    int      _ppl_bits;   // 4
    uint32_t _pad3;       // 4
    // CL4
    void*    _m0[7];      // 56
    uint64_t _m0_extra;   // 8
    // CL5
    void*    _m1[7];      // 56
    uint32_t _width;      // 4
    uint32_t _height;     // 4
};
static_assert(sizeof(FullLarge) == 384, "");

struct CompactLarge {
    uint64_t _ctx;
    uint64_t _handle0;
    uint64_t _handle1;
    uint64_t _sp2;
    uint64_t _sp6;
    uint64_t _hash0;
    uint64_t _hash1;
    uint64_t _v0d;
    uint64_t _samp_hash;
    uint64_t _m0_0;
    uint64_t _m0_extra;
    uint64_t _m1_0;
    uint32_t _width;
};
static_assert(sizeof(CompactLarge) == 104, "");

inline uint64_t consume(const FullLarge* v) {
    return reinterpret_cast<uint64_t>(v->_ctx) ^ v->_handle0 ^ v->_handle1
         ^ reinterpret_cast<uint64_t>(v->_sp2[0])
         ^ reinterpret_cast<uint64_t>(v->_sp6[0]) ^ v->_hash0 ^ v->_hash1
         ^ reinterpret_cast<uint64_t>(v->_v0d) ^ v->_samp_hash
         ^ reinterpret_cast<uint64_t>(v->_m0[0]) ^ v->_m0_extra
         ^ reinterpret_cast<uint64_t>(v->_m1[0]) ^ (uint64_t)v->_width;
}
inline uint64_t consume(const CompactLarge& v) {
    return v._ctx ^ v._handle0 ^ v._handle1
         ^ v._sp2
         ^ v._sp6 ^ v._hash0 ^ v._hash1
         ^ v._v0d ^ v._samp_hash
         ^ v._m0_0 ^ v._m0_extra
         ^ v._m1_0 ^ (uint64_t)v._width;
}

// ─── config ───────────────────────────────────────────────────────────────────

constexpr uint32_t COUNT_PER_TYPE = 320'000;
constexpr uint32_t NUM_TYPES      = 4;
constexpr uint32_t TOTAL_ELEMS    = COUNT_PER_TYPE * NUM_TYPES;
constexpr uint32_t QUERY_COUNT    = 10'000'000;
constexpr int      TRIALS         = 10;

// ─── timing ───────────────────────────────────────────────────────────────────

using Clock = std::chrono::steady_clock;
using Ns    = std::chrono::nanoseconds;
static volatile uint64_t g_sink = 0;

// ─── utilities ───────────────────────────────────────────────────────────────

static uint64_t lcg_next(uint64_t& s) {
    s = s * 6364136223846793005ULL + 1442695040888963407ULL;
    return s >> 33;
}

template <typename V>
static void fill_raw(V& v, uint64_t& seed) {
    uint8_t* p = reinterpret_cast<uint8_t*>(&v);
    for (size_t i = 0; i < sizeof(V); i += 8) {
        uint64_t val = lcg_next(seed);
        std::memcpy(p + i, &val, 8);
    }
}

static std::string fmt2(double v) {
    std::ostringstream o;
    o << std::fixed << std::setprecision(2) << v;
    return o.str();
}

// ─── query generation ────────────────────────────────────────────────────────
// frac=0: sequential cycling. frac=1: full Fisher-Yates shuffle.
static std::vector<uint32_t> make_queries(double frac, uint64_t seed) {
    std::vector<uint32_t> q(QUERY_COUNT);
    for (uint32_t i = 0; i < QUERY_COUNT; ++i) q[i] = i % TOTAL_ELEMS;
    uint32_t steps = static_cast<uint32_t>(frac * QUERY_COUNT);
    for (uint32_t i = 0; i < steps; ++i) {
        uint32_t j = i + static_cast<uint32_t>(lcg_next(seed) % (QUERY_COUNT - i));
        std::swap(q[i], q[j]);
    }
    return q;
}

// ─── data containers ─────────────────────────────────────────────────────────

struct ContiguousData {
    std::vector<CompactTiny>   tiny;
    std::vector<CompactSmall>  small;
    std::vector<CompactMedium> medium;
    std::vector<CompactLarge>  large;
};

// Same structs as heap-fragmented but stored by value in contiguous arrays.
struct ContiguousFullData {
    std::vector<FullTiny>   tiny;
    std::vector<FullSmall>  small;
    std::vector<FullMedium> medium;
    std::vector<FullLarge>  large;
};

struct HeapData {
    std::vector<FullTiny*>   tiny;
    std::vector<FullSmall*>  small;
    std::vector<FullMedium*> medium;
    std::vector<FullLarge*>  large;
    ~HeapData() {
        for (auto p : tiny)   delete p;
        for (auto p : small)  delete p;
        for (auto p : medium) delete p;
        for (auto p : large)  delete p;
    }
};

static ContiguousData make_contiguous(uint64_t seed) {
    ContiguousData d;
    d.tiny.resize(COUNT_PER_TYPE);
    d.small.resize(COUNT_PER_TYPE);
    d.medium.resize(COUNT_PER_TYPE);
    d.large.resize(COUNT_PER_TYPE);
    for (auto& v : d.tiny)   fill_raw(v, seed);
    for (auto& v : d.small)  fill_raw(v, seed);
    for (auto& v : d.medium) fill_raw(v, seed);
    for (auto& v : d.large)  fill_raw(v, seed);
    return d;
}

static ContiguousFullData make_contiguous_full(uint64_t seed) {
    ContiguousFullData d;
    d.tiny.resize(COUNT_PER_TYPE);
    d.small.resize(COUNT_PER_TYPE);
    d.medium.resize(COUNT_PER_TYPE);
    d.large.resize(COUNT_PER_TYPE);
    for (auto& v : d.tiny)   fill_raw(v, seed);
    for (auto& v : d.small)  fill_raw(v, seed);
    for (auto& v : d.medium) fill_raw(v, seed);
    for (auto& v : d.large)  fill_raw(v, seed);
    return d;
}

static HeapData make_heap(uint64_t seed) {
    HeapData d;
    d.tiny.resize(COUNT_PER_TYPE);
    d.small.resize(COUNT_PER_TYPE);
    d.medium.resize(COUNT_PER_TYPE);
    d.large.resize(COUNT_PER_TYPE);

    struct AllocEntry { uint8_t type; uint32_t idx; };
    std::vector<AllocEntry> order;
    order.reserve(TOTAL_ELEMS);
    for (int t = 0; t < (int)NUM_TYPES; ++t)
        for (uint32_t i = 0; i < COUNT_PER_TYPE; ++i)
            order.push_back({(uint8_t)t, i});
    uint64_t fseed = seed ^ 0xFEEDFACEULL;
    for (int i = (int)TOTAL_ELEMS - 1; i > 0; --i) {
        int j = static_cast<int>(lcg_next(fseed) % (i + 1));
        std::swap(order[i], order[j]);
    }

    for (auto& e : order) {
        switch (e.type) {
            case 0: d.tiny[e.idx]   = new FullTiny;   fill_raw(*d.tiny[e.idx],   seed); break;
            case 1: d.small[e.idx]  = new FullSmall;  fill_raw(*d.small[e.idx],  seed); break;
            case 2: d.medium[e.idx] = new FullMedium; fill_raw(*d.medium[e.idx], seed); break;
            case 3: d.large[e.idx]  = new FullLarge;  fill_raw(*d.large[e.idx],  seed); break;
        }
    }
    return d;
}

// ─── bench ───────────────────────────────────────────────────────────────────

static double bench_contiguous(const ContiguousData& d, double frac) {
    double sum = 0.0;
    for (int t = 0; t < TRIALS; ++t) {
        uint64_t qt = 0xDEADBEEFULL + static_cast<uint64_t>(t) * 7919;
        auto queries = make_queries(frac, qt);
        auto t0 = Clock::now();
        uint64_t acc = 0;
        for (uint32_t q : queries) {
            uint32_t idx = q % COUNT_PER_TYPE;
            switch (q / COUNT_PER_TYPE) {
                case 0: acc ^= consume(d.tiny[idx]);   break;
                case 1: acc ^= consume(d.small[idx]);  break;
                case 2: acc ^= consume(d.medium[idx]); break;
                case 3: acc ^= consume(d.large[idx]);  break;
            }
        }
        g_sink = acc;
        auto t1 = Clock::now();
        sum += static_cast<double>(std::chrono::duration_cast<Ns>(t1 - t0).count()) / QUERY_COUNT;
    }
    return sum / TRIALS;
}

static double bench_contiguous_full(const ContiguousFullData& d, double frac) {
    double sum = 0.0;
    for (int t = 0; t < TRIALS; ++t) {
        uint64_t qt = 0xDEADBEEFULL + static_cast<uint64_t>(t) * 7919;
        auto queries = make_queries(frac, qt);
        auto t0 = Clock::now();
        uint64_t acc = 0;
        for (uint32_t q : queries) {
            uint32_t idx = q % COUNT_PER_TYPE;
            switch (q / COUNT_PER_TYPE) {
                case 0: acc ^= consume(&d.tiny[idx]);   break;
                case 1: acc ^= consume(&d.small[idx]);  break;
                case 2: acc ^= consume(&d.medium[idx]); break;
                case 3: acc ^= consume(&d.large[idx]);  break;
            }
        }
        g_sink = acc;
        auto t1 = Clock::now();
        sum += static_cast<double>(std::chrono::duration_cast<Ns>(t1 - t0).count()) / QUERY_COUNT;
    }
    return sum / TRIALS;
}

static double bench_heap(const HeapData& d, double frac) {
    double sum = 0.0;
    for (int t = 0; t < TRIALS; ++t) {
        uint64_t qt = 0xDEADBEEFULL + static_cast<uint64_t>(t) * 7919;
        auto queries = make_queries(frac, qt);
        auto t0 = Clock::now();
        uint64_t acc = 0;
        for (uint32_t q : queries) {
            uint32_t idx = q % COUNT_PER_TYPE;
            switch (q / COUNT_PER_TYPE) {
                case 0: acc ^= consume(d.tiny[idx]);   break;
                case 1: acc ^= consume(d.small[idx]);  break;
                case 2: acc ^= consume(d.medium[idx]); break;
                case 3: acc ^= consume(d.large[idx]);  break;
            }
        }
        g_sink = acc;
        auto t1 = Clock::now();
        sum += static_cast<double>(std::chrono::duration_cast<Ns>(t1 - t0).count()) / QUERY_COUNT;
    }
    return sum / TRIALS;
}

// ─── main ────────────────────────────────────────────────────────────────────

int main()
{
    constexpr double FRACS[]       = {0.0, 0.02, 0.04, 0.06, 0.08, 0.10, 0.15, 0.20, 0.25, 0.30, 0.40, 0.50, 0.75, 1.0};
    constexpr const char* LABELS[] = {"0%", "2%", "4%", "6%", "8%", "10%", "15%", "20%", "25%", "30%", "40%", "50%", "75%", "100%"};
    constexpr int N_FRACS = 14;

    double compact_mb = COUNT_PER_TYPE * (40.0 + 56.0 + 80.0 + 104.0) / (1024*1024);
    double full_mb    = COUNT_PER_TYPE * (64.0 + 128.0 + 256.0 + 384.0) / (1024*1024);

    std::cout << "\nMixed-type cache fragmentation benchmark\n"
              << TOTAL_ELEMS << " elements total ("
              << COUNT_PER_TYPE << " x each type)  |  "
              << QUERY_COUNT << " queries/trial  |  "
              << TRIALS << " trials averaged\n"
              << "0% = type-sequential cycling  100% = fully random\n\n"
              << "  compact structs  (40/56/80/104 B): ~" << fmt2(compact_mb) << " MB\n"
              << "  full structs (64/128/256/384 B): ~" << fmt2(full_mb) << " MB\n";

    std::ofstream md("mixed_type_cache_fragment_benchmark.md");
    md << "# Mixed-Type Cache Fragmentation Benchmark\n\n"
       << TOTAL_ELEMS << " elements (" << COUNT_PER_TYPE << " × 4 types)  |  "
       << QUERY_COUNT << " queries/trial  |  " << TRIALS << " trials averaged\n\n"
       << "- **Contiguous compact:** stripped structs (40/56/80/104 B) stored by value in packed arrays\n"
       << "- **Contiguous full:** original structs (64/128/256/384 B) stored by value in packed arrays\n"
       << "- **Heap fragmented:** original structs allocated via `new` in random mixed-type order\n\n"
       << "---\n\n";

    double c_results[N_FRACS];
    double f_results[N_FRACS];
    double h_results[N_FRACS];

    // ── contiguous compact ────────────────────────────────────────────────────
    {
        std::cout << "\n  allocating contiguous compact arrays..." << std::flush;
        auto contig = make_contiguous(0xCAFEBABEULL);
        std::cout << " done\n\n"
                  << "── Contiguous compact ──\n"
                  << std::left  << std::setw(10) << "random%"
                  << std::right << std::setw(12) << "ns/query"
                  << std::right << std::setw(12) << "slowdown\n"
                  << std::string(34, '-') << "\n";
        double base = 1.0;
        for (int i = 0; i < N_FRACS; ++i) {
            c_results[i] = bench_contiguous(contig, FRACS[i]);
            if (i == 0) base = c_results[i];
            std::cout << std::left  << std::setw(10) << LABELS[i]
                      << std::right << std::setw(12) << fmt2(c_results[i])
                      << std::right << std::setw(12) << (fmt2(c_results[i]/base) + "x") << "\n";
        }
    }

    // ── contiguous full ───────────────────────────────────────────────────────
    {
        std::cout << "\n  allocating contiguous full arrays..." << std::flush;
        auto full = make_contiguous_full(0xCAFEBABEULL);
        std::cout << " done\n\n"
                  << "── Contiguous full ──\n"
                  << std::left  << std::setw(10) << "random%"
                  << std::right << std::setw(12) << "ns/query"
                  << std::right << std::setw(12) << "slowdown"
                  << std::right << std::setw(16) << "vs compact\n"
                  << std::string(50, '-') << "\n";
        double base = 1.0;
        for (int i = 0; i < N_FRACS; ++i) {
            f_results[i] = bench_contiguous_full(full, FRACS[i]);
            if (i == 0) base = f_results[i];
            std::cout << std::left  << std::setw(10) << LABELS[i]
                      << std::right << std::setw(12) << fmt2(f_results[i])
                      << std::right << std::setw(12) << (fmt2(f_results[i]/base) + "x")
                      << std::right << std::setw(16) << (fmt2(f_results[i]/c_results[i]) + "x") << "\n";
        }
    }

    // ── heap fragmented ───────────────────────────────────────────────────────
    {
        std::cout << "\n  allocating " << TOTAL_ELEMS << " heap objects..." << std::flush;
        auto heap = make_heap(0xCAFEBABEULL);
        std::cout << " done\n\n"
                  << "── Heap fragmented ──\n"
                  << std::left  << std::setw(10) << "random%"
                  << std::right << std::setw(12) << "ns/query"
                  << std::right << std::setw(12) << "slowdown"
                  << std::right << std::setw(16) << "vs compact"
                  << std::right << std::setw(14) << "vs full\n"
                  << std::string(64, '-') << "\n";
        double base = 1.0;
        for (int i = 0; i < N_FRACS; ++i) {
            h_results[i] = bench_heap(heap, FRACS[i]);
            if (i == 0) base = h_results[i];
            std::cout << std::left  << std::setw(10) << LABELS[i]
                      << std::right << std::setw(12) << fmt2(h_results[i])
                      << std::right << std::setw(12) << (fmt2(h_results[i]/base) + "x")
                      << std::right << std::setw(16) << (fmt2(h_results[i]/c_results[i]) + "x")
                      << std::right << std::setw(14) << (fmt2(h_results[i]/f_results[i]) + "x") << "\n";
        }
    }

    // ── combined markdown table ───────────────────────────────────────────────
    md << "## Results (ns/query)\n\n"
       << "| random% | compact | full | heap | full/compact | heap/compact | heap/full |\n"
       << "|--:|--:|--:|--:|--:|--:|--:|\n";
    for (int i = 0; i < N_FRACS; ++i) {
        md << "| " << LABELS[i]
           << " | " << fmt2(c_results[i])
           << " | " << fmt2(f_results[i])
           << " | " << fmt2(h_results[i])
           << " | " << fmt2(f_results[i]/c_results[i]) << "x"
           << " | " << fmt2(h_results[i]/c_results[i]) << "x"
           << " | " << fmt2(h_results[i]/f_results[i]) << "x"
           << " |\n";
    }
    md << "\n---\n*Generated by mixed_type_cache_fragment_benchmark.cpp*\n";

    std::cout << "\nResults written to mixed_type_cache_fragment_benchmark.md\n";
    return 0;
}
