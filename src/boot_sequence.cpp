#include "boot_sequence.h"

namespace terry {

const std::string& atuin_art() {
    // Kaiju detection alert panel
    static const std::string art =
        "  *    .      *    .   *    .      *    .    *    .      *    .  \n"
        "    .    *  .    *   .    *   .   *   .    *   .    *  .    *  \n"
        "\n"
        "           +==========================================+\n"
        "           |  /!\\    KAIJU DETECTION NETWORK   /!\\   |\n"
        "           +==========================================+\n"
        "           |                                          |\n"
        "           |   SEISMIC ANOMALY ........ CONFIRMED     |\n"
        "           |   RADIATION SIGNATURE .... GODZILLA      |\n"
        "           |   PACIFIC DEPTH CONTACT .. ESTABLISHED   |\n"
        "           |   SIZE ESTIMATE .......... COLOSSAL       |\n"
        "           |                                          |\n"
        "           |         [ G  O  J  I  R  A ]            |\n"
        "           |                                          |\n"
        "           +==========================================+\n"
        "\n"
        "  *    .      *    .   *    .      *    .    *    .      *    .  \n"
        "    .    *  .    *   .    *   .   *   .    *   .    *  .    *  \n";
    return art;
}

const std::vector<BootLine>& boot_script() {
    static const std::vector<BootLine> script = {
        { 180, "GODZILLA v1.0 \xe2\x80\x94 KAIJU TERMINAL" },
        { 220, "" },
        { 280, "INITIALISING KAIJU DETECTION SYSTEMS..." },
        { 350, "CALIBRATING RADIATION SENSORS.............. ELEVATED" },
        { 300, "CONNECTING TO G-FORCE NETWORK.............. STANDBY" },
        { 320, "SCANNING PACIFIC OCEAN DEPTHS.............. CONTACT" },
        { 300, "LOADING MASER CANNON PROTOCOLS............. ARMED" },
        { 280, "CHECKING MONSTER ZERO CONTAINMENT.......... FAILED" },
        { 220, "ACTIVATING SEISMIC MONITORING.............. ACTIVE" },
        { 180, "ENGAGING NUCLEAR PULSE TRACKING............ ONLINE" },
        { 160, "" },
        { 160, "WARNING: ANOMALOUS READINGS IN SECTOR 7" },
        { 140, "WARNING: PACIFIC FLEET IS NOT RESPONDING" },
        { 140, "" },
        { 300, "GODZILLA: ...",                                true },
        { 250, "          [ROAR]",                             true },
        { 200, "",                                             false },
        { 150, "          THE CITY IS YOURS.",                 true },
    };
    return script;
}

} // namespace terry
