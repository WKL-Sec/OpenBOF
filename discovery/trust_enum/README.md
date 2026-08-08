# Trust Enum BOF
Cobalt Strike BOF that enumerates AD domain trusts via `DsEnumerateDomainTrustsW`.

## Files

- `trust_enum.c` :- source
- `trust_enum.x64.o` / `trust_enum.x86.o` :- compiled objects
- `trust_enum.cna` :- Aggressor script, registers the `trust-enum` command

## Usage

Load `trust_enum.cna` in Cobalt Strike, then:

```
beacon> trust-enum ghost.corp.local
```
<img width="504" height="524" alt="image" src="https://github.com/user-attachments/assets/6ed03689-32a9-4a89-9dae-0b8ca4dcc93f" />


## Output

For each non-primary trust: NetBIOS/DNS name, flags (hex), direction (inbound/outbound), forest membership, and trust attributes (hex).

## Build (Linux, mingw-w64)

```bash
sudo apt install mingw-w64

x86_64-w64-mingw32-gcc -c trust_enum.c -o trust_enum.x64.o
i686-w64-mingw32-gcc   -c trust_enum.c -o trust_enum.x86.o
```

Requires `beacon.h` from the CS SDK. `Netapi32` is resolved at runtime via Beacon's `NETAPI32$` import prefix.
