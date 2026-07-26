# BOF Registry

A community maintained repository of Beacon Object Files (BOFs) for the offensive security community.

## Overview

BOF Registry is a centralized collection of Beacon Object Files designed to make BOFs easier to discover, share, and maintain. The goal of this project is to provide a trusted resource where practitioners can find existing BOFs, contribute new capabilities, and collaborate on improving the ecosystem.

Whether you're a red team operator, security researcher, or developer, this repository aims to simplify access to high quality BOFs while encouraging community contributions and long term maintenance.

## Goals

- Maintain a centralized collection of publicly available BOFs.
- Encourage community contributions and collaboration.
- Improve discoverability through consistent organization and documentation.
- Preserve attribution and licensing for contributed projects.
- Provide examples and documentation to help users understand and use each BOF.

## Repository Structure

```text
.
├── bofs/
│   ├── discovery/
│   ├── credential-access/
│   ├── defense-evasion/
│   ├── execution/
│   ├── lateral-movement/
│   ├── persistence/
│   ├── privilege-escalation/
│   ├── reconnaissance/
│   └── ...
├── docs/
├── examples/
└── README.md
```

## Contributing

Community contributions are welcome.

Before submitting a pull request, please ensure:

- The BOF is publicly releasable.
- Documentation includes a description, supported platforms, required arguments, and example usage.
- The original author is credited.
- The applicable license is included.
- The BOF has been tested and builds successfully.

Please open an issue to discuss significant additions or changes before submitting a large pull request.

## Attribution

This repository serves as a centralized index and collection of community developed BOFs. Unless otherwise noted, all intellectual property remains with the original authors. Please respect the license associated with each individual project.

## License

This repository is licensed under the MIT License.

Individual BOFs may be distributed under different licenses. Refer to the license accompanying each BOF before using or redistributing it.

## Disclaimer

This project is intended for authorized security testing, research, and educational purposes only. Users are responsible for ensuring their activities comply with all applicable laws, regulations, and organizational policies. The maintainers assume no responsibility for misuse of the software contained within this repository.
