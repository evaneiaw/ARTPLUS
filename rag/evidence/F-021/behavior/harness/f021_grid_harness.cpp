#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstdlib>

struct Params {
    double unused0;
    double R;
    void*  unused1;
    double rInner;
    double baseline;
    double angle;
    uint64_t flag;
};

typedef void (*GenFn)(void*, const Params*);
typedef void* (*RefFn)(void*);
typedef uint64_t (*CountFn)(void*);

struct Vec { void* begin; void* end; void* cap; };

static const wchar_t* APPDIR = L"C:\\Esko\\bg_prog_artpro+_v240\\ArtPro+.app\\Contents\\Windows";
static const wchar_t* DLLPATH = L"C:\\Esko\\bg_prog_artpro+_v240\\ArtPro+.app\\Contents\\Windows\\DocumentWarp.dll";

static void dumpGrid(const char* label, void* grid, RefFn getNodes, CountFn getRows, CountFn getCols) {
    if (!grid) { printf("%s: null grid\n", label); return; }
    unsigned long long rows = getRows(grid), cols = getCols(grid);
    Vec* v = (Vec*)getNodes(grid);
    unsigned long long n = 0;
    if (v && v->begin && v->end) n = (unsigned long long)(((char*)v->end - (char*)v->begin) / 0xC0);
    printf("%s: rows=%llu cols=%llu nodes=%llu\n", label, rows, cols, n);
    unsigned long long maxprint = n < 5 ? n : 5;
    for (unsigned long long i = 0; i < maxprint; ++i) {
        char* node = (char*)v->begin + i * 0xC0;
        printf("  node[%llu] p=(%+.9f,%+.9f) flags=%d,%d,%d,%d\n", i,
            *(double*)(node + 0x08), *(double*)(node + 0x18),
            (int)node[0x40], (int)node[0x68], (int)node[0x90], (int)node[0xB8]);
        printf("      c1=(%+.9f,%+.9f) c2=(%+.9f,%+.9f) c3=(%+.9f,%+.9f) c4=(%+.9f,%+.9f)\n",
            *(double*)(node + 0x28), *(double*)(node + 0x38),
            *(double*)(node + 0x50), *(double*)(node + 0x60),
            *(double*)(node + 0x78), *(double*)(node + 0x88),
            *(double*)(node + 0xA0), *(double*)(node + 0xB0));
    }
}

int main(int argc, char** argv) {
    double R = 200.0, rInner = 100.0, baseline = 0.5, angle = 1.3962957506260034;
    unsigned long long flag = 0;
    if (argc > 1) R = atof(argv[1]);
    if (argc > 2) rInner = atof(argv[2]);
    if (argc > 3) baseline = atof(argv[3]);
    if (argc > 4) angle = atof(argv[4]);
    if (argc > 5) flag = _strtoui64(argv[5], 0, 10);

    SetDllDirectoryW(APPDIR);
    HMODULE h = LoadLibraryW(DLLPATH);
    if (!h) { printf("LoadLibrary failed: %lu\n", (unsigned long)GetLastError()); return 1; }

    GenFn gen = (GenFn)GetProcAddress(h,
        "?GetWarpGridFromParameters@DocumentWarp@@YA?AV?$variant@V?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@std@@W4CreateGridErrorType@DocumentWarp@@@std@@AEBUConicalLabelParameters@1@@Z");
    RefFn getSource = (RefFn)GetProcAddress(h,
        "?GetSource@WarpGrid@DocumentWarp@@QEBAAEBV?$shared_ptr@$$CBVGrid@DocumentWarp@@@std@@XZ");
    RefFn getDest = (RefFn)GetProcAddress(h,
        "?GetDestination@WarpGrid@DocumentWarp@@QEBAAEBV?$shared_ptr@$$CBVGrid@DocumentWarp@@@std@@XZ");
    RefFn getNodes = (RefFn)GetProcAddress(h,
        "?GetNodes@Grid@DocumentWarp@@QEBAAEBV?$vector@UGridNode@DocumentWarp@@V?$allocator@UGridNode@DocumentWarp@@@std@@@std@@XZ");
    CountFn getRows = (CountFn)GetProcAddress(h, "?GetRowCount@Grid@DocumentWarp@@QEBA_KXZ");
    CountFn getCols = (CountFn)GetProcAddress(h, "?GetColumnCount@Grid@DocumentWarp@@QEBA_KXZ");
    if (!gen || !getSource || !getDest || !getNodes || !getRows || !getCols) return 2;

    Params p;
    p.unused0 = 0.0; p.R = R; p.unused1 = 0; p.rInner = rInner;
    p.baseline = baseline; p.angle = angle; p.flag = flag;

    unsigned char buf[256];
    for (int i = 0; i < 256; ++i) buf[i] = 0;
    gen(buf, &p);

    unsigned char idx = buf[16];
    printf("params R=%.6f rInner=%.6f base=%.6f angle=%.9f flag=%llu -> index=%u\n",
        R, rInner, baseline, angle, flag, (unsigned)idx);
    if (idx == 0) {
        void* warp = *(void**)buf;
        void* srcRef = getSource(warp);
        void* dstRef = getDest(warp);
        void* srcGrid = srcRef ? *(void**)srcRef : 0;
        void* dstGrid = dstRef ? *(void**)dstRef : 0;
        dumpGrid("SOURCE", srcGrid, getNodes, getRows, getCols);
        dumpGrid("DEST", dstGrid, getNodes, getRows, getCols);
    } else {
        printf("error code=%d\n", *(int*)buf);
    }
    return 0;
}
