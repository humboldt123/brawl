// Country lookup for the DWC_ND requests.
#include <DWC/dwci_nd.h>

// Indexed by the country part of the simple address id.
static const char* s_countryCodes[0xb2] = {
    NULL, "JP", NULL, NULL, NULL, NULL, NULL, NULL,
    "AI", "AG", "AR", "AW", "BS", "BB", "BZ", "BO",
    "BR", "VG", "CA", "KY", "CL", "CO", "CR", "DM",
    "DO", "EC", "SV", "GF", "GD", "GP", "GT", "GY",
    "HT", "HN", "JM", "MQ", "MX", "MS", "AN", "NI",
    "PA", "PY", "PE", "KN", "LC", "VC", "SR", "TT",
    "TC", "US", "UY", "VI", "VE", NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    "AL", "AU", "AT", "BE", "BA", "BW", "BG", "HR",
    "CY", "CZ", "DK", "EE", "FI", "FR", "DE", "GR",
    "HU", "IS", "IE", "IT", "LV", "LS", "LI", "LT",
    "LU", "MK", "MT", "ME", "MZ", "NA", "NL", "NZ",
    "NO", "PL", "PT", "RO", "RU", "RS", "SK", "SI",
    "ZA", "ES", "SZ", "SE", "CH", "TR", "GB", "ZM",
    "ZW", NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    "TW", NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    "KR", NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    "HK", "MO", NULL, NULL, NULL, NULL, NULL, NULL,
    "ID", "SG", "TH", "PH", "MY", NULL, NULL, NULL,
    "CN", NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    "AE", "IN", "EG", "OM", "QA", "KW", "SA", "SY",
    "BH", "JO",
};

const char* DWCi_SCUTILGetISOCountryCodeA2(void) {
    u32 addressId = SCGetSimpleAddressID();
    u32 country;
    if (addressId == -1) {
        return 0;
    }
    country = addressId >> 24;
    if (country >= 0xb2) {
        return 0;
    }
    return s_countryCodes[country];
}
