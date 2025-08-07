#ifndef XDP_APP_INFO_PORTABLE_PRIVATE_H
#define XDP_APP_INFO_PORTABLE_PRIVATE_H

#include "xdp-app-info-private.h"
#include <stdint.h>

XdpAppInfo *xdp_app_info_portable_new (uint32_t pid,
                                       int *pidfd,
                                       GError **error);

#endif // XDP_APP_INFO_PORTABLE_PRIVATE_H
