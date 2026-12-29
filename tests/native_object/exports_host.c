int native_probe_export(int value);

int native_probe_host(int (*missing)(int)) {
    if (missing) return 1;
    return native_probe_export(41) != 42 ? 2 : 0;
}
