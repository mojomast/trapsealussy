#ifndef TRAPSEAL_H
#define TRAPSEAL_H

#include <stddef.h>

#define TS_TEXT 128
#define TS_REPORT 8192

typedef enum {
    TS_ROUTE_DRY_TRAP,
    TS_ROUTE_SIPHONAGE_VENT,
    TS_ROUTE_BIOFILM,
    TS_ROUTE_LEAK_BACKFLOW,
    TS_ROUTE_EMERGENCY_STOP,
    TS_ROUTE_UNKNOWN
} TsRoute;

typedef struct {
    char room[TS_TEXT];
    char fixture_type[TS_TEXT];
    char drain_type[TS_TEXT];
    char smell_profile[TS_TEXT];
    char season_context[TS_TEXT];
    char weather_context[TS_TEXT];
    char recent_changes[TS_TEXT];
    char actions_tried[TS_TEXT];
    int use_frequency_days;
    int days_since_last_use;
    int intensity;
    int localized;
    int floor_drain;
    int gurgle;
    int bubble;
    int slow_drain;
    int backup;
    int visible_leak;
    int insects;
    int biofilm;
    int repeated_after_refill;
    int recurrence_days;
    int multi_fixture;
    int natural_gas_suspected;
    int illness_symptoms;
    int chemical_mixing;
    int fan_hvac_pressure;
    int recent_plumbing_work;
    int renter;
    int multi_unit;
    int vulnerable_residents;
    int septic;
} TsCase;

typedef struct {
    TsRoute route;
    int red_flag;
    int evaporation_score;
    int siphonage_score;
    int biofilm_score;
    int leak_backflow_score;
    int refill_interval_days;
    char title[TS_TEXT];
    char rationale[768];
    char safe_action[1024];
    char escalation[1024];
} TsAssessment;

void ts_case_defaults(TsCase *c);
int ts_parse_file(const char *path, TsCase *c, char *err, size_t errlen);
TsAssessment ts_assess(const TsCase *c);
const char *ts_route_name(TsRoute route);
void ts_render_assessment(const TsCase *c, const TsAssessment *a, char *out, size_t outlen);
void ts_render_report(const TsCase *c, const TsAssessment *a, char *out, size_t outlen);
void ts_render_sample(char *out, size_t outlen);
int ts_truthy(const char *s);
int ts_contains_ci(const char *haystack, const char *needle);

#endif
