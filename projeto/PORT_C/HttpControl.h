/* j2c v4: HttpControl (de HttpControl.java) */
#ifndef J2C_HTTPCONTROL_H
#define J2C_HTTPCONTROL_H

typedef struct HttpControl {
    int32_t __cls;
} HttpControl;

extern const char * HttpControl_CONTENT_TYPE;
extern const char * HttpControl_RES_STR_CODE;
extern const char * HttpControl__user_agent;
extern int32_t HttpControl__conn_timeout_time;
extern int32_t HttpControl__so_timeout_time;

void HttpControl___init(HttpControl *self);
HttpControl *HttpControl_new(void);
HttpEntity * HttpControl_connect(HttpUriRequest * httpUriRequest);
int8_t * HttpControl_connectGetBinary(const char * str);
const char * HttpControl_connectPost(const char * str, const char * str2);
const char * HttpControl_setUserAgent(const char * str, const char * str2, const char * str3, const char * str4, const char * str5);
void HttpControl__clinit(void);
#endif
