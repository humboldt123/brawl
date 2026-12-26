// Service locator helpers: fetch the token that DWC_ND downloads need.
#include <DWC/dwci_nd.h>

static SvlResult* s_svlResult;

int DWC_SvlInit(void) {
    s_svlResult = 0;
    return 1;
}

void DWC_SvlCleanup(void) {
    s_svlResult = 0;
}

int DWC_SvlGetTokenAsync(const char* service, SvlResult* result) {
    s_svlResult = result;
    return DWCi_Auth_Svl_StartAuthentication(service, DWC_Alloc, DWC_Free);
}

int DWC_SvlProcess(void) {
    SvlResult* result;
    int error;
    if (DWCi_Auth_IsFinished()) {
        if (DWCi_Auth_IsSucceeded()) {
            result = (SvlResult*)s_svlResult;
            if (result != 0) {
                *result = *DWCi_Auth_GetSvlResult();
            }
            if (strlen(result->token) == 0) {
                DWCi_SetError(16, -24101);
                return 4;
            }
            return 3;
        }
        error = DWCi_Auth_GetErrorCode();
        switch (error) {
        case -20100:
        case -20101:
        case -20102:
        case -20103:
        case -20104:
        case -20105:
        case -20106:
        case -20107:
        case -20108:
        case -20109:
        case -20110:
            error -= 4000;
            break;
        default:
            if (error <= -20111 && error >= -20999) {
                error -= 4000;
            } else if (error <= -23000 && error >= -23999) {
                error -= 2000;
            } else {
                DWC_Printf(0x1000000, "[svl] Unknown Error Code:%d\n", error);
            }
            break;
        }
        DWCi_SetError(16, error);
        return 4;
    }
    DWCi_Auth_ProcessAuthentication();
    return 2;
}
