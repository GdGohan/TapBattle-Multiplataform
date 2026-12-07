/* j2c v4: NetFile (de NetFile.java) */
#ifndef J2C_NETFILE_H
#define J2C_NETFILE_H

typedef struct NetFile {
    int32_t __cls;
} NetFile;


void NetFile___init(NetFile *self);
NetFile *NetFile_new(void);
bool NetFile_netAvailable(void);
void NetFile_netBegin(const char * url, const char * path);
int32_t NetFile_netState(void);
void NetFile_netCancel(void);
void NetFile_saveIcon(const char * src, const char * dst, int32_t x, int32_t y, int32_t size);
#endif
