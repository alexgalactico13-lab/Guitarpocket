#pragma once
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
// Lógica pura (sin JUCE) para poder probarla de forma aislada.
namespace gp {
inline std::string lower(std::string s) {
    for (auto& c : s) c = (char) std::tolower((unsigned char) c);
    return s;
}
inline std::string recommendType(const std::vector<std::string>& found) {
    for (auto* t : { "ASIO", "Windows Audio (Low Latency Mode)", "Windows Audio (Exclusive Mode)",
                     "Windows Audio", "DirectSound" })
        if (std::find(found.begin(), found.end(), t) != found.end()) return t;
    return found.empty() ? "" : found.front();
}
inline std::string inputWarning(const std::string& name) {
    if (name.empty()) return "Sin entrada activa. Conecta el adaptador y revisa Privacidad > Micrófono en Windows.";
    auto n = lower(name);
    if (n.find("mic") != std::string::npos)
        return "Entrada de micrófono (experimental): baja impedancia, posible pérdida de agudos, ruido y saturación.";
    return "Entrada detectada. La señal real se comprobará en la Etapa 2.";
}
inline double latencyMs(int inSamples, int outSamples, double rate) {
    return rate > 0 ? 1000.0 * (inSamples + outSamples) / rate : 0.0;
}
}
