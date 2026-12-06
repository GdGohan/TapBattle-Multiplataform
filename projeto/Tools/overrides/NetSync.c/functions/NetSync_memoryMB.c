int32_t NetSync_memoryMB(void) {
    int64_t mb = Runtime_maxMemory() / (1024 * 1024);
    return (int32_t)(mb < 1 ? 1 : mb > 1000000 ? 1000000 : mb);
}
