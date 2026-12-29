namespace native_probe {
extern "C" int native_probe_export(int value) {
    return value + 1;
}
}

extern "C" int native_probe_missing(int) __attribute__((weak));
extern "C" int native_probe_host(int (*missing)(int));

int main() {
    return native_probe_host(native_probe_missing);
}
