const char *__asan_default_options() { // NOLINT(*-reserved-identifier, *-identifier-naming, misc-use-internal-linkage)
    return "detect_leaks=1";
}
