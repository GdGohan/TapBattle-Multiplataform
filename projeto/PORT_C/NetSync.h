/* j2c v4: NetSync (de NetSync.java) */
#ifndef J2C_NETSYNC_H
#define J2C_NETSYNC_H

typedef struct NetSync {
    int32_t __cls;
} NetSync;

extern int32_t NetSync_CHARS;
extern int32_t NetSync_CARDS;
extern int32_t NetSync_MAX_FILE;
extern const char * * NetSync_SIM_FILES;
extern File * NetSync_overlay;
extern bool NetSync_iAmReference;
extern int32_t NetSync_weakestMemMB;
extern int32_t NetSync_HEADER;
extern int32_t NetSync_HASHES;

void NetSync___init(NetSync *self);
NetSync *NetSync_new(void);
File * NetSync_overlayFile(const char * filename, File * current);
void NetSync_clear(void);
int32_t NetSync_memoryMB(void);
int8_t * NetSync_readSmall(File * f);
bool NetSync_isLogicType(int32_t t);
int32_t NetSync_getIntLE(int8_t * b, int32_t at);
int32_t NetSync_mix(int32_t h, int8_t * b, int32_t n);
int32_t NetSync_fingerprint(File * f);
int32_t NetSync_logicFingerprint(File * f, int64_t len);
int32_t NetSync_hashFiles(Context * ctx, const char * * names);
void NetSync_putByte(ByteArrayOutputStream * o, int32_t v);
void NetSync_putInt(ByteArrayOutputStream * o, int32_t v);
int32_t NetSync_getInt(int8_t * b, int32_t at);
void NetSync_readFully(InputStream * in, int8_t * b, int32_t len);
int8_t * NetSync_buildHello(Context * ctx, bool server, int32_t mem);
bool NetSync_peerIsReference(int32_t mine, int32_t peer, bool iAmServer, bool peerIsServer);
int8_t * NetSync_handshake(Context * ctx, InputStream * in, OutputStream * out, bool server, File * cacheDir);
void NetSync__clinit(void);
#endif
