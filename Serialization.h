#pragma once
#include <sstream>
#include <string>
#include <iomanip>
#include <map>
#include <vector>
#include "GameMemento.h"

inline uint32_t crc32(const std::string& data) {
    static uint32_t table[256];
    static bool inited = false;
    if (!inited) {
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k)
                c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            table[i] = c;
        }
        inited = true;
    }
    uint32_t crc = 0xFFFFFFFFu;
    for (unsigned char ch : data) {
        crc = table[(crc ^ ch) & 0xFFu] ^ (crc >> 8);
    }
    return crc ^ 0xFFFFFFFFu;
}

inline std::string jsonEscape(const std::string& s) {
    std::ostringstream os;
    os << std::hex << std::uppercase << std::setfill('0');
    for (unsigned char c : s) {
        switch (c) {
        case '"':  os << "\\\""; break;
        case '\\': os << "\\\\"; break;
        case '\n': os << "\\n";  break;
        case '\r': os << "\\r";  break;
        case '\t': os << "\\t";  break;
        case '\b': os << "\\b";  break;
        case '\f': os << "\\f";  break;
        default:
            if (c < 0x20) os << "\\u" << std::setw(4) << int(c);
            else          os << char(c);
        }
    }
    return os.str();
}

inline void writeIntMap(std::ostringstream& os, const std::map<std::string, int>& m) {
    os << '{';
    bool first = true;
    for (const auto& kv : m) {
        if (!first) os << ',';
        first = false;
        os << '"' << jsonEscape(kv.first) << "\":" << kv.second;
    }
    os << '}';
}

inline void writeStringArray(std::ostringstream& os,
    const std::vector<std::string>& v) {
    os << '[';
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) os << ',';
        os << '"' << jsonEscape(v[i]) << '"';
    }
    os << ']';
}

inline void writeIntArray(std::ostringstream& os, const std::vector<int>& v) {
    os << '[';
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) os << ',';
        os << v[i];
    }
    os << ']';
}


inline std::string serializeMemento(const GameMemento& m) {
    std::ostringstream os;

    os << '{';

    // ---- units ----
    os << "\"units\":[";
    for (size_t i = 0; i < m.units.size(); ++i) {
        const UnitData& u = m.units[i];
        if (i) os << ',';
        os << '{'
            << "\"type\":\"" << jsonEscape(u.type) << "\","
            << "\"id\":" << u.id << ','
            << "\"hp\":" << u.hp << ",\"maxhp\":" << u.maxhp << ','
            << "\"armorhp\":" << u.armorhp << ",\"armoreff\":" << u.armoreff << ','
            << "\"damage\":" << u.damage << ",\"range\":" << u.range
            << ",\"dmgtype\":" << u.dmgtype << ','
            << "\"evasion\":" << u.evasion << ','
            << "\"msCur\":" << u.msCur << ",\"msMax\":" << u.msMax << ','
            << "\"x\":" << u.x << ",\"y\":" << u.y << ','
            << "\"effects\":";
        writeIntMap(os, u.effects);
        os << '}';
    }
    os << "],";

    // ---- bases ----
    os << "\"bases\":[";
    for (size_t i = 0; i < m.bases.size(); ++i) {
        const BaseData& b = m.bases[i];
        if (i) os << ',';
        os << '{'
            << "\"curHp\":" << b.curHp << ",\"maxHp\":" << b.maxHp << ",\"armorEff\":" << b.armorEff << ','
            << "\"max_units\":" << b.max_units << ','
            << "\"wood\":" << b.wood << ",\"metal\":" << b.metal
            << ",\"magic\":" << b.magic << ','
            << "\"x\":" << b.x << ",\"y\":" << b.y << ','
            << "\"researched\":";
        writeStringArray(os, b.researched);
        os << ",\"unitsIds\":";
        writeIntArray(os, b.unitsIds);
        os << '}';
    }
    os << "],";

    // ---- map ----
    os << "\"map\":{"
        << "\"width\":" << m.map.width << ','     
        << "\"height\":" << m.map.height << ','
        << "\"maxUnits\":" << m.map.max_units << ','
        << "\"terrainTypes\":[";
    for (size_t y = 0; y < m.map.TerrainType.size(); ++y) {
        if (y) os << ',';
        writeIntArray(os, m.map.TerrainType[y]);
    }
    os << "]},";

    // ---- neutral objects ----
    os << "\"objects\":[";
    for (size_t i = 0; i < m.objects.size(); ++i) {
        const NeutralObjectsData& o = m.objects[i];
        if (i) os << ',';
        os << '{'
            << "\"type\":\"" << jsonEscape(o.type) << "\","
            << "\"x\":" << o.x << ",\"y\":" << o.y << ','
            << "\"count\":" << o.count << ','
            << "\"params\":";
        writeIntMap(os, o.params);
        os << '}';
    }
    os << "],";

    // ---- buildings ----
    os << "\"buildings\":[";
    for (size_t i = 0; i < m.buildings.size(); ++i) {
        const BuildingData& b = m.buildings[i];
        if (i) os << ',';
        os << '{'
            << "\"type\":\"" << jsonEscape(b.type) << "\","
            << "\"x\":" << b.x << ",\"y\":" << b.y
            << '}';
    }
    os << "],";

    // ---- progress ----
    os << "\"progress\":{"
        << "\"unitIdCount\":" << m.progress.unitIdCount
        << "},";

    // ---- meta ----
    os << "\"version\":" << m.version;

    os << '}';
    return os.str();
}