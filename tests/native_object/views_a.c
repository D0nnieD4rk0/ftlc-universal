typedef struct { const unsigned char *data; long long len; } caller_view;

int view_one(caller_view);
int view_mixed(int, caller_view, int, caller_view, int);
caller_view view_return(caller_view);

int main(void) {
    const unsigned char first[] = { 3, 5, 7 };
    const unsigned char second[] = { 11, 13 };
    caller_view a = { first, 3 };
    caller_view b = { second, 2 };
    if (view_one(a) != 15) return 1;
    if (view_mixed(17, a, 19, b, 23) != 98) return 2;
    caller_view result = view_return(b);
    if (result.data != second) return 3;
    if (result.len != 2) return 4;
    return 0;
}
