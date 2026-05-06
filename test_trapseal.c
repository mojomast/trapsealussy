#include "greatest.h"
#include "trapseal.h"

#include <stdio.h>
#include <string.h>

static TsCase base_case(void) {
    TsCase c;
    ts_case_defaults(&c);
    return c;
}

TEST dry_floor_drain_identified(void) {
    TsCase c = base_case();
    snprintf(c.fixture_type, sizeof(c.fixture_type), "floor drain");
    snprintf(c.smell_profile, sizeof(c.smell_profile), "sewer odor");
    snprintf(c.season_context, sizeof(c.season_context), "winter dry");
    c.floor_drain = 1;
    c.use_frequency_days = 45;
    c.days_since_last_use = 60;
    c.localized = 1;
    TsAssessment a = ts_assess(&c);
    ASSERT_EQ(TS_ROUTE_DRY_TRAP, a.route);
    ASSERT(a.evaporation_score >= 5);
    ASSERT(a.refill_interval_days <= 30);
    PASS();
}

TEST siphonage_beats_refill_loop(void) {
    TsCase c = base_case();
    snprintf(c.smell_profile, sizeof(c.smell_profile), "sewer smell");
    c.days_since_last_use = 3;
    c.gurgle = 1;
    c.bubble = 1;
    c.slow_drain = 1;
    c.repeated_after_refill = 1;
    c.recurrence_days = 2;
    TsAssessment a = ts_assess(&c);
    ASSERT_EQ(TS_ROUTE_SIPHONAGE_VENT, a.route);
    ASSERT(a.siphonage_score >= 5);
    ASSERT(strstr(a.escalation, "plumber") != NULL || strstr(a.escalation, "licensed") != NULL);
    PASS();
}

TEST backup_is_emergency_stop(void) {
    TsCase c = base_case();
    c.backup = 1;
    c.intensity = 9;
    TsAssessment a = ts_assess(&c);
    ASSERT_EQ(TS_ROUTE_EMERGENCY_STOP, a.route);
    ASSERT_EQ(1, a.red_flag);
    ASSERT(strstr(a.safe_action, "Do not continue") != NULL);
    PASS();
}

TEST suspected_gas_routes_away_from_diy(void) {
    TsCase c = base_case();
    snprintf(c.smell_profile, sizeof(c.smell_profile), "natural gas / mercaptan smell");
    TsAssessment a = ts_assess(&c);
    ASSERT_EQ(TS_ROUTE_EMERGENCY_STOP, a.route);
    ASSERT(strstr(a.escalation, "utility") != NULL);
    PASS();
}

TEST biofilm_boundary_not_trap_failure(void) {
    TsCase c = base_case();
    snprintf(c.smell_profile, sizeof(c.smell_profile), "musty organic slime odor");
    c.biofilm = 1;
    c.days_since_last_use = 1;
    c.use_frequency_days = 1;
    TsAssessment a = ts_assess(&c);
    ASSERT_EQ(TS_ROUTE_BIOFILM, a.route);
    ASSERT(a.biofilm_score >= 4);
    PASS();
}

TEST leak_concern_routes_professional(void) {
    TsCase c = base_case();
    c.visible_leak = 1;
    c.slow_drain = 1;
    TsAssessment a = ts_assess(&c);
    ASSERT_EQ(TS_ROUTE_LEAK_BACKFLOW, a.route);
    ASSERT(strstr(a.escalation, "plumber") != NULL || strstr(a.escalation, "landlord") != NULL);
    PASS();
}

TEST reminder_adapts_to_recurrence(void) {
    TsCase c = base_case();
    c.floor_drain = 1;
    c.use_frequency_days = 60;
    c.days_since_last_use = 70;
    c.recurrence_days = 20;
    TsAssessment a = ts_assess(&c);
    ASSERT_EQ(10, a.refill_interval_days);
    PASS();
}

TEST sample_parse_and_report_contains_disclaimer(void) {
    char sample[TS_REPORT];
    char report[TS_REPORT];
    TsCase c;
    TsAssessment a;
    char err[128];
    FILE *f;
    ts_render_sample(sample, sizeof(sample));
    f = fopen("test_case.sample", "w");
    ASSERT(f != NULL);
    fputs(sample, f);
    fclose(f);
    ASSERT(ts_parse_file("test_case.sample", &c, err, sizeof(err)));
    a = ts_assess(&c);
    ts_render_assessment(&c, &a, report, sizeof(report));
    ASSERT(strstr(report, "not a gas detector") != NULL);
    ASSERT(strstr(report, "dry trap") != NULL);
    remove("test_case.sample");
    PASS();
}

TEST report_includes_timeline_observations(void) {
    TsCase c = base_case();
    char report[TS_REPORT];
    snprintf(c.room, sizeof(c.room), "Guest bath");
    snprintf(c.fixture_type, sizeof(c.fixture_type), "sink");
    snprintf(c.actions_tried, sizeof(c.actions_tried), "added water yesterday");
    c.gurgle = 1;
    c.repeated_after_refill = 1;
    TsAssessment a = ts_assess(&c);
    ts_render_report(&c, &a, report, sizeof(report));
    ASSERT(strstr(report, "Guest bath") != NULL);
    ASSERT(strstr(report, "added water yesterday") != NULL);
    ASSERT(strstr(report, "repeated_after_refill=yes") != NULL);
    ASSERT(strstr(report, "code compliance") != NULL);
    PASS();
}

TEST comparator_boundary_no_code_compliance_claim(void) {
    TsCase c = base_case();
    char out[TS_REPORT];
    TsAssessment a = ts_assess(&c);
    ts_render_assessment(&c, &a, out, sizeof(out));
    ASSERT(strstr(out, "code-compliance") != NULL);
    ASSERT(strstr(out, "certificate") != NULL);
    PASS();
}

SUITE(trapseal_suite) {
    RUN_TEST(dry_floor_drain_identified);
    RUN_TEST(siphonage_beats_refill_loop);
    RUN_TEST(backup_is_emergency_stop);
    RUN_TEST(suspected_gas_routes_away_from_diy);
    RUN_TEST(biofilm_boundary_not_trap_failure);
    RUN_TEST(leak_concern_routes_professional);
    RUN_TEST(reminder_adapts_to_recurrence);
    RUN_TEST(sample_parse_and_report_contains_disclaimer);
    RUN_TEST(report_includes_timeline_observations);
    RUN_TEST(comparator_boundary_no_code_compliance_claim);
}

GREATEST_MAIN_DEFS();

int main(int argc, char **argv) {
    GREATEST_MAIN_BEGIN();
    RUN_SUITE(trapseal_suite);
    GREATEST_MAIN_END();
}
