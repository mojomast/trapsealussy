#include "trapseal.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void ts_copy(char *dst, size_t n, const char *src) {
    if (!dst || n == 0) return;
    if (!src) src = "";
    snprintf(dst, n, "%s", src);
}

static char *trim(char *s) {
    char *end;
    while (*s && isspace((unsigned char)*s)) s++;
    if (*s == 0) return s;
    end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end)) *end-- = 0;
    return s;
}

int ts_contains_ci(const char *haystack, const char *needle) {
    size_t nl, i, j;
    if (!haystack || !needle) return 0;
    nl = strlen(needle);
    if (nl == 0) return 1;
    for (i = 0; haystack[i]; i++) {
        for (j = 0; j < nl; j++) {
            if (!haystack[i + j]) return 0;
            if (tolower((unsigned char)haystack[i + j]) != tolower((unsigned char)needle[j])) break;
        }
        if (j == nl) return 1;
    }
    return 0;
}

int ts_truthy(const char *s) {
    if (!s) return 0;
    while (*s && isspace((unsigned char)*s)) s++;
    return ts_contains_ci(s, "yes") || ts_contains_ci(s, "true") ||
           ts_contains_ci(s, "present") || ts_contains_ci(s, "y") ||
           strcmp(s, "1") == 0 || ts_contains_ci(s, "on");
}

void ts_case_defaults(TsCase *c) {
    memset(c, 0, sizeof(*c));
    ts_copy(c->room, sizeof(c->room), "unknown room");
    ts_copy(c->fixture_type, sizeof(c->fixture_type), "unknown fixture");
    ts_copy(c->drain_type, sizeof(c->drain_type), "unknown drain");
    ts_copy(c->smell_profile, sizeof(c->smell_profile), "unknown");
    ts_copy(c->season_context, sizeof(c->season_context), "normal");
    ts_copy(c->weather_context, sizeof(c->weather_context), "not recorded");
    ts_copy(c->recent_changes, sizeof(c->recent_changes), "not recorded");
    ts_copy(c->actions_tried, sizeof(c->actions_tried), "not recorded");
    c->use_frequency_days = 7;
    c->days_since_last_use = 0;
    c->intensity = 3;
    c->localized = 1;
    c->recurrence_days = -1;
}

static void set_field(TsCase *c, const char *key, const char *value) {
    int n = atoi(value);
    if (strcmp(key, "room") == 0) ts_copy(c->room, sizeof(c->room), value);
    else if (strcmp(key, "fixture_type") == 0 || strcmp(key, "fixture") == 0) ts_copy(c->fixture_type, sizeof(c->fixture_type), value);
    else if (strcmp(key, "drain_type") == 0) ts_copy(c->drain_type, sizeof(c->drain_type), value);
    else if (strcmp(key, "smell_profile") == 0 || strcmp(key, "smell") == 0) ts_copy(c->smell_profile, sizeof(c->smell_profile), value);
    else if (strcmp(key, "season_context") == 0 || strcmp(key, "season") == 0) ts_copy(c->season_context, sizeof(c->season_context), value);
    else if (strcmp(key, "weather_context") == 0 || strcmp(key, "weather") == 0) ts_copy(c->weather_context, sizeof(c->weather_context), value);
    else if (strcmp(key, "recent_changes") == 0) ts_copy(c->recent_changes, sizeof(c->recent_changes), value);
    else if (strcmp(key, "actions_tried") == 0 || strcmp(key, "actions") == 0) ts_copy(c->actions_tried, sizeof(c->actions_tried), value);
    else if (strcmp(key, "use_frequency_days") == 0) c->use_frequency_days = n;
    else if (strcmp(key, "days_since_last_use") == 0 || strcmp(key, "last_use_days") == 0) c->days_since_last_use = n;
    else if (strcmp(key, "intensity") == 0) c->intensity = n;
    else if (strcmp(key, "localized") == 0) c->localized = ts_truthy(value);
    else if (strcmp(key, "floor_drain") == 0) c->floor_drain = ts_truthy(value);
    else if (strcmp(key, "gurgle") == 0 || strcmp(key, "gurgling") == 0) c->gurgle = ts_truthy(value);
    else if (strcmp(key, "bubble") == 0 || strcmp(key, "bubbling") == 0) c->bubble = ts_truthy(value);
    else if (strcmp(key, "slow_drain") == 0) c->slow_drain = ts_truthy(value);
    else if (strcmp(key, "backup") == 0 || strcmp(key, "sewage_backup") == 0) c->backup = ts_truthy(value);
    else if (strcmp(key, "visible_leak") == 0 || strcmp(key, "leak") == 0) c->visible_leak = ts_truthy(value);
    else if (strcmp(key, "insects") == 0) c->insects = ts_truthy(value);
    else if (strcmp(key, "biofilm") == 0 || strcmp(key, "slime") == 0) c->biofilm = ts_truthy(value);
    else if (strcmp(key, "repeated_after_refill") == 0) c->repeated_after_refill = ts_truthy(value);
    else if (strcmp(key, "recurrence_days") == 0) c->recurrence_days = n;
    else if (strcmp(key, "multi_fixture") == 0 || strcmp(key, "whole_house") == 0) c->multi_fixture = ts_truthy(value);
    else if (strcmp(key, "natural_gas_suspected") == 0 || strcmp(key, "gas_suspected") == 0) c->natural_gas_suspected = ts_truthy(value);
    else if (strcmp(key, "illness_symptoms") == 0 || strcmp(key, "symptoms") == 0) c->illness_symptoms = ts_truthy(value);
    else if (strcmp(key, "chemical_mixing") == 0) c->chemical_mixing = ts_truthy(value);
    else if (strcmp(key, "fan_hvac_pressure") == 0 || strcmp(key, "hvac") == 0) c->fan_hvac_pressure = ts_truthy(value);
    else if (strcmp(key, "recent_plumbing_work") == 0) c->recent_plumbing_work = ts_truthy(value);
    else if (strcmp(key, "renter") == 0) c->renter = ts_truthy(value);
    else if (strcmp(key, "multi_unit") == 0) c->multi_unit = ts_truthy(value);
    else if (strcmp(key, "vulnerable_residents") == 0) c->vulnerable_residents = ts_truthy(value);
    else if (strcmp(key, "septic") == 0) c->septic = ts_truthy(value);
}

int ts_parse_file(const char *path, TsCase *c, char *err, size_t errlen) {
    FILE *f;
    char line[512];
    int lineno = 0;
    ts_case_defaults(c);
    f = fopen(path, "r");
    if (!f) {
        snprintf(err, errlen, "could not open input file: %s", path);
        return 0;
    }
    while (fgets(line, sizeof(line), f)) {
        char *p, *eq, *key, *val;
        lineno++;
        p = trim(line);
        if (*p == 0 || *p == '#') continue;
        eq = strchr(p, '=');
        if (!eq) {
            snprintf(err, errlen, "line %d is not key=value", lineno);
            fclose(f);
            return 0;
        }
        *eq = 0;
        key = trim(p);
        val = trim(eq + 1);
        set_field(c, key, val);
    }
    fclose(f);
    return 1;
}

const char *ts_route_name(TsRoute route) {
    switch (route) {
        case TS_ROUTE_DRY_TRAP: return "dry trap / evaporated seal likely";
        case TS_ROUTE_SIPHONAGE_VENT: return "possible siphonage or venting issue";
        case TS_ROUTE_BIOFILM: return "biofilm or organic drain odor likely";
        case TS_ROUTE_LEAK_BACKFLOW: return "leak, backflow, or branch-drain concern";
        case TS_ROUTE_EMERGENCY_STOP: return "safety stop: route away from DIY";
        default: return "unknown / observe and document";
    }
}

static int red_flag_case(const TsCase *c) {
    int gas_words = ts_contains_ci(c->smell_profile, "natural gas") || ts_contains_ci(c->smell_profile, "mercaptan");
    int strong_whole = (c->intensity >= 8 && (c->multi_fixture || !c->localized));
    return c->natural_gas_suspected || c->backup || c->illness_symptoms ||
           c->chemical_mixing || gas_words || strong_whole ||
           (c->multi_unit && c->multi_fixture) || (c->vulnerable_residents && c->intensity >= 7);
}

static int dry_context(const TsCase *c) {
    return ts_contains_ci(c->season_context, "dry") || ts_contains_ci(c->season_context, "winter") ||
           ts_contains_ci(c->season_context, "heating") || ts_contains_ci(c->weather_context, "dry") ||
           ts_contains_ci(c->weather_context, "dehumid");
}

TsAssessment ts_assess(const TsCase *c) {
    TsAssessment a;
    memset(&a, 0, sizeof(a));
    a.red_flag = red_flag_case(c);

    if (c->days_since_last_use >= 14) a.evaporation_score += 3;
    if (c->days_since_last_use >= 30) a.evaporation_score += 2;
    if (c->use_frequency_days >= 14) a.evaporation_score += 2;
    if (c->floor_drain || ts_contains_ci(c->fixture_type, "floor")) a.evaporation_score += 2;
    if (dry_context(c)) a.evaporation_score += 1;
    if (c->localized) a.evaporation_score += 1;
    if (ts_contains_ci(c->smell_profile, "sewer") || ts_contains_ci(c->smell_profile, "rotten egg")) a.evaporation_score += 1;

    if (c->gurgle) a.siphonage_score += 3;
    if (c->bubble) a.siphonage_score += 2;
    if (c->slow_drain) a.siphonage_score += 2;
    if (c->multi_fixture) a.siphonage_score += 3;
    if (c->repeated_after_refill) a.siphonage_score += 3;
    if (c->recurrence_days >= 0 && c->recurrence_days <= 7) a.siphonage_score += 2;
    if (c->fan_hvac_pressure) a.siphonage_score += 1;
    if (c->recent_plumbing_work) a.siphonage_score += 2;

    if (c->biofilm || ts_contains_ci(c->smell_profile, "must") || ts_contains_ci(c->smell_profile, "slime") || ts_contains_ci(c->smell_profile, "organic")) a.biofilm_score += 4;
    if (c->insects) a.biofilm_score += 1;
    if (!ts_contains_ci(c->smell_profile, "sewer") && !ts_contains_ci(c->smell_profile, "rotten")) a.biofilm_score += 1;

    if (c->visible_leak) a.leak_backflow_score += 4;
    if (c->backup) a.leak_backflow_score += 6;
    if (c->multi_fixture) a.leak_backflow_score += 2;
    if (c->slow_drain) a.leak_backflow_score += 1;

    if (a.red_flag) a.route = TS_ROUTE_EMERGENCY_STOP;
    else if (a.siphonage_score >= 5) a.route = TS_ROUTE_SIPHONAGE_VENT;
    else if (a.leak_backflow_score >= 4) a.route = TS_ROUTE_LEAK_BACKFLOW;
    else if (a.biofilm_score >= 4 && a.evaporation_score < 5) a.route = TS_ROUTE_BIOFILM;
    else if (a.evaporation_score >= 5) a.route = TS_ROUTE_DRY_TRAP;
    else a.route = TS_ROUTE_UNKNOWN;

    if (c->recurrence_days > 7) a.refill_interval_days = c->recurrence_days / 2;
    else if (c->floor_drain || c->use_frequency_days >= 30) a.refill_interval_days = dry_context(c) ? 14 : 30;
    else if (c->use_frequency_days >= 14) a.refill_interval_days = dry_context(c) ? 14 : 21;
    else a.refill_interval_days = 30;
    if (a.refill_interval_days < 7) a.refill_interval_days = 7;
    if (a.refill_interval_days > 60) a.refill_interval_days = 60;

    ts_copy(a.title, sizeof(a.title), ts_route_name(a.route));
    snprintf(a.rationale, sizeof(a.rationale),
             "Scores: evaporation=%d, siphonage/vent=%d, biofilm=%d, leak/backflow=%d. Fixture=%s, room=%s, smell=%s, unused_days=%d, localized=%s.",
             a.evaporation_score, a.siphonage_score, a.biofilm_score, a.leak_backflow_score,
             c->fixture_type, c->room, c->smell_profile, c->days_since_last_use, c->localized ? "yes" : "no");

    if (a.route == TS_ROUTE_EMERGENCY_STOP) {
        ts_copy(a.safe_action, sizeof(a.safe_action),
                "Do not continue drain experiments. Leave/ventilate if safe, avoid flames or switches if gas is suspected, avoid chemical mixing, and keep people/pets away from backup or strong odor areas.");
        ts_copy(a.escalation, sizeof(a.escalation),
                "Call emergency services/utility for suspected gas leak, sewage backup, severe symptoms, or unsafe conditions. Contact landlord/building management or a licensed plumber for multi-unit, repeated, or persistent sewer odor.");
    } else if (a.route == TS_ROUTE_DRY_TRAP) {
        snprintf(a.safe_action, sizeof(a.safe_action),
                 "Likely safe household check: add plain water to the rarely used drain/trap, ventilate, document whether odor fades, and set a refill reminder every %d days. Do not mix drain chemicals.",
                 a.refill_interval_days);
        ts_copy(a.escalation, sizeof(a.escalation),
                "Escalate if odor returns within about a week after refill, appears at multiple fixtures, or is accompanied by gurgling, bubbling, slow drains, leaks, backup, symptoms, or strong gas-like odor.");
    } else if (a.route == TS_ROUTE_SIPHONAGE_VENT) {
        ts_copy(a.safe_action, sizeof(a.safe_action),
                "Document when gurgling/bubbling/slow drains occur and whether nearby fixture use triggers odor. A one-time water refill may be noted, but do not repeat DIY refill loops as the solution.");
        ts_copy(a.escalation, sizeof(a.escalation),
                "Schedule landlord/licensed plumber inspection for possible venting, siphonage, branch-drain, or pressure issue, especially after recent plumbing/HVAC changes.");
    } else if (a.route == TS_ROUTE_BIOFILM) {
        ts_copy(a.safe_action, sizeof(a.safe_action),
                "Pattern fits local drain-surface hygiene more than trap-seal failure. Clean visible strainer/stopper surfaces using ordinary non-mixed household cleaning methods and document recurrence.");
        ts_copy(a.escalation, sizeof(a.escalation),
                "Escalate if sewer-gas character, repeated dry trap, gurgling, slow drains, backup, leaks, or symptoms appear.");
    } else if (a.route == TS_ROUTE_LEAK_BACKFLOW) {
        ts_copy(a.safe_action, sizeof(a.safe_action),
                "Avoid contact with suspect water/waste, document stains/leaks/backflow, ventilate if safe, and do not disassemble plumbing beyond visible inspection.");
        ts_copy(a.escalation, sizeof(a.escalation),
                "Contact landlord or licensed plumber promptly; use emergency services for sewage backup, blackwater, severe odor, symptoms, or unsafe conditions.");
    } else {
        ts_copy(a.safe_action, sizeof(a.safe_action),
                "Record timing, fixture use, fans/HVAC state, weather, visible leaks, and whether a plain-water refill changes the odor. Avoid chemical mixing and unsafe disassembly.");
        ts_copy(a.escalation, sizeof(a.escalation),
                "Escalate if persistent, strong, multi-fixture, associated with symptoms, backup, suspected gas, or repeated after refill.");
    }
    return a;
}

void ts_render_assessment(const TsCase *c, const TsAssessment *a, char *out, size_t outlen) {
    snprintf(out, outlen,
        "Trapseal assessment\n"
        "===================\n"
        "Safety disclaimer: Trapseal is not a gas detector, plumbing inspection, code-compliance certificate, or emergency service. Evacuate/call professionals for strong sewer gas, sewage backup, symptoms, suspected gas leak, or unsafe conditions.\n\n"
        "Fixture: %s — %s (%s)\n"
        "Route: %s\n"
        "%s\n\n"
        "Action card:\n- %s\n\n"
        "Escalation threshold:\n- %s\n\n"
        "Reminder cadence: %d days when the fixture is rarely used or after a helpful refill check.\n",
        c->room, c->fixture_type, c->drain_type, a->title, a->rationale,
        a->safe_action, a->escalation, a->refill_interval_days);
}

void ts_render_report(const TsCase *c, const TsAssessment *a, char *out, size_t outlen) {
    snprintf(out, outlen,
        "Trapseal plumber/landlord report\n"
        "================================\n"
        "This report is an observation summary only; it does not claim gas detection, code compliance, or a plumbing diagnosis.\n\n"
        "Fixture/area: %s / %s / %s\n"
        "Smell profile: %s, intensity %d/10, localized=%s, multi-fixture=%s\n"
        "Use pattern: normally every %d day(s), last used %d day(s) ago, floor drain=%s\n"
        "Symptoms: gurgle=%s, bubble=%s, slow_drain=%s, backup=%s, visible_leak=%s, biofilm/slime=%s, repeated_after_refill=%s, recurrence_days=%d\n"
        "Context: season='%s', weather='%s', fan/HVAC pressure=%s, recent plumbing work=%s, recent changes='%s'\n"
        "Household: renter=%s, multi_unit=%s, septic=%s, vulnerable_residents=%s\n"
        "Actions tried: %s\n\n"
        "Trapseal route: %s\n"
        "Rationale: %s\n"
        "Requested professional focus: %s\n",
        c->room, c->fixture_type, c->drain_type,
        c->smell_profile, c->intensity, c->localized ? "yes" : "no", c->multi_fixture ? "yes" : "no",
        c->use_frequency_days, c->days_since_last_use, c->floor_drain ? "yes" : "no",
        c->gurgle ? "yes" : "no", c->bubble ? "yes" : "no", c->slow_drain ? "yes" : "no", c->backup ? "yes" : "no", c->visible_leak ? "yes" : "no", c->biofilm ? "yes" : "no", c->repeated_after_refill ? "yes" : "no", c->recurrence_days,
        c->season_context, c->weather_context, c->fan_hvac_pressure ? "yes" : "no", c->recent_plumbing_work ? "yes" : "no", c->recent_changes,
        c->renter ? "yes" : "no", c->multi_unit ? "yes" : "no", c->septic ? "yes" : "no", c->vulnerable_residents ? "yes" : "no",
        c->actions_tried, a->title, a->rationale, a->escalation);
}

void ts_render_sample(char *out, size_t outlen) {
    snprintf(out, outlen,
        "# Trapseal sample key=value input\n"
        "room=Basement laundry\n"
        "fixture_type=floor drain\n"
        "drain_type=floor drain trap\n"
        "smell_profile=sewer / rotten egg near drain\n"
        "season_context=winter heating season dry air\n"
        "weather_context=dry week, dehumidifier running\n"
        "use_frequency_days=45\n"
        "days_since_last_use=50\n"
        "intensity=5\n"
        "localized=yes\n"
        "floor_drain=yes\n"
        "gurgle=no\n"
        "bubble=no\n"
        "slow_drain=no\n"
        "backup=no\n"
        "visible_leak=no\n"
        "biofilm=no\n"
        "repeated_after_refill=no\n"
        "recurrence_days=-1\n"
        "multi_fixture=no\n"
        "natural_gas_suspected=no\n"
        "illness_symptoms=no\n"
        "chemical_mixing=no\n"
        "fan_hvac_pressure=no\n"
        "recent_plumbing_work=no\n"
        "renter=no\n"
        "multi_unit=no\n"
        "vulnerable_residents=no\n"
        "septic=no\n"
        "recent_changes=no recent plumbing work\n"
        "actions_tried=none yet\n");
}
