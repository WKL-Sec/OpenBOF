#include <windows.h>
#include <dsgetdc.h>
#include <stdio.h>
#include "beacon.h"

#pragma comment(lib, "Netapi32.lib")

DECLSPEC_IMPORT DWORD WINAPI NETAPI32$DsEnumerateDomainTrustsW(LPWSTR, ULONG, PDS_DOMAIN_TRUSTSW*, PULONG);
DECLSPEC_IMPORT size_t __cdecl MSVCRT$wcslen(const wchar_t* str);

void go(char* args, int len) {
    datap parser;
    wchar_t* server = NULL;
    PDS_DOMAIN_TRUSTSW trusts = NULL;
    ULONG trustCount = 0;
    DWORD result;
    DWORD i;
    
    BeaconDataParse(&parser, args, len);
    server = (wchar_t*)BeaconDataExtract(&parser, NULL);
    
    if (server != NULL && MSVCRT$wcslen(server) == 0) {
        server = NULL;
    }
    
    BeaconPrintf(CALLBACK_OUTPUT, "[*] Enumerating domain trusts");
    if (server) {
        BeaconPrintf(CALLBACK_OUTPUT, "    Server: %S", server);
    } else {
        BeaconPrintf(CALLBACK_OUTPUT, "    Server: (current domain)");
    }
    
    result = NETAPI32$DsEnumerateDomainTrustsW(
        server,
        DS_DOMAIN_VALID_FLAGS,
        &trusts,
        &trustCount
    );
    
    if (result != ERROR_SUCCESS) {
        BeaconPrintf(CALLBACK_ERROR, "[-] DsEnumerateDomainTrustsW failed: %lu", result);
        return;
    }

    for (i = 0; i < trustCount; i++) {
        PDS_DOMAIN_TRUSTSW trust = &trusts[i];

        if (trust->Flags & DS_DOMAIN_PRIMARY)
            continue;

        BeaconPrintf(CALLBACK_OUTPUT, "\nTrust:");
        BeaconPrintf(CALLBACK_OUTPUT, "  NetBIOS Name : %S", trust->NetbiosDomainName);
        BeaconPrintf(CALLBACK_OUTPUT, "  DNS Name     : %S", trust->DnsDomainName);
        BeaconPrintf(CALLBACK_OUTPUT, "  Flags        : 0x%08X", trust->Flags);
        BeaconPrintf(CALLBACK_OUTPUT, "  Direction:");

        if (trust->Flags & DS_DOMAIN_DIRECT_INBOUND)
            BeaconPrintf(CALLBACK_OUTPUT, "    Inbound");
        if (trust->Flags & DS_DOMAIN_DIRECT_OUTBOUND)
            BeaconPrintf(CALLBACK_OUTPUT, "    Outbound");
        if (!(trust->Flags & (DS_DOMAIN_DIRECT_INBOUND | DS_DOMAIN_DIRECT_OUTBOUND)))
            BeaconPrintf(CALLBACK_OUTPUT, "    Bidirectional / Unknown");

        if (trust->Flags & DS_DOMAIN_IN_FOREST)
            BeaconPrintf(CALLBACK_OUTPUT, "  Type         : Parent/Child (In Forest)");
        else
            BeaconPrintf(CALLBACK_OUTPUT, "  Type         : External / Forest");

        BeaconPrintf(CALLBACK_OUTPUT, "  Trust Attr   : 0x%08X", trust->TrustAttributes);
    }

    BeaconPrintf(CALLBACK_OUTPUT, "\n[*] Trust enumeration complete");
}
