#include "trapseal.h"

#include <getopt.h>
#include <stdio.h>
#include <string.h>

static void print_help(const char *prog) {
    printf("Trapseal — plumbing trap-seal sewer-odor triage CLI\n\n");
    printf("Usage:\n");
    printf("  %s --help\n", prog);
    printf("  %s sample\n", prog);
    printf("  %s assess <key=value-file>\n", prog);
    printf("  %s report <key=value-file>\n\n", prog);
    printf("Commands:\n");
    printf("  sample   Print a complete sample case file.\n");
    printf("  assess   Print a drain seal action card with deterministic triage.\n");
    printf("  report   Print a plumber/landlord-ready observation report.\n\n");
    printf("Input format: one key=value per line; '#' starts comments. Fields include room, fixture_type, smell_profile, use_frequency_days, days_since_last_use, localized, floor_drain, gurgle, bubble, slow_drain, backup, biofilm, repeated_after_refill, recurrence_days, multi_fixture, natural_gas_suspected, illness_symptoms, chemical_mixing, renter, multi_unit.\n\n");
    printf("Safety: Trapseal is not a gas detector, code-compliance tool, emergency service, or substitute for licensed plumbing inspection. Evacuate/call professionals for strong sewer gas, sewage backup, symptoms, suspected gas leak, or unsafe conditions. Do not mix drain chemicals.\n");
}

static int load_and_assess(const char *path, int report) {
    TsCase c;
    TsAssessment a;
    char err[256];
    char out[TS_REPORT];
    if (!ts_parse_file(path, &c, err, sizeof(err))) {
        fprintf(stderr, "trapseal: %s\n", err);
        return 2;
    }
    a = ts_assess(&c);
    if (report) ts_render_report(&c, &a, out, sizeof(out));
    else ts_render_assessment(&c, &a, out, sizeof(out));
    fputs(out, stdout);
    return 0;
}

int main(int argc, char **argv) {
    static struct option long_options[] = {
        {"help", no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };
    int opt;
    while ((opt = getopt_long(argc, argv, "h", long_options, NULL)) != -1) {
        switch (opt) {
            case 'h': print_help(argv[0]); return 0;
            default: print_help(argv[0]); return 2;
        }
    }
    if (optind >= argc) {
        print_help(argv[0]);
        return 0;
    }
    if (strcmp(argv[optind], "sample") == 0) {
        char out[TS_REPORT];
        ts_render_sample(out, sizeof(out));
        fputs(out, stdout);
        return 0;
    }
    if (strcmp(argv[optind], "assess") == 0) {
        if (optind + 1 >= argc) {
            fprintf(stderr, "trapseal: assess requires an input file\n");
            return 2;
        }
        return load_and_assess(argv[optind + 1], 0);
    }
    if (strcmp(argv[optind], "report") == 0) {
        if (optind + 1 >= argc) {
            fprintf(stderr, "trapseal: report requires an input file\n");
            return 2;
        }
        return load_and_assess(argv[optind + 1], 1);
    }
    fprintf(stderr, "trapseal: unknown command '%s'\n", argv[optind]);
    print_help(argv[0]);
    return 2;
}
