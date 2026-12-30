typedef struct { const unsigned char *data; long long len; } defining_view;

int view_one(defining_view value) {
    int sum = 0;
    for (long long i = 0; i < value.len; i++) sum += value.data[i];
    return sum;
}

int view_mixed(int a, defining_view first, int b, defining_view second, int c) {
    return a + view_one(first) + b + view_one(second) + c;
}

defining_view view_return(defining_view value) {
    return value;
}
