#include "../src/devices/Advisor.h"
#include <cmath>
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("FALLO: %s\n", #x); return 1; }
int main() {
    CHECK(gp::recommendType({"DirectSound", "Windows Audio"}) == "Windows Audio");
    CHECK(gp::recommendType({"Windows Audio", "ASIO"}) == "ASIO");
    CHECK(gp::recommendType({}).empty());
    CHECK(gp::inputWarning("").find("Sin entrada") == 0);
    CHECK(gp::inputWarning("Microphone (Realtek)").find("experimental") != std::string::npos);
    CHECK(std::abs(gp::latencyMs(240, 240, 48000) - 10.0) < 1e-9);
    CHECK(gp::latencyMs(1, 1, 0) == 0.0);
    std::puts("OK: 7 comprobaciones");
}
