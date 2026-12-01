# MSIX and Microsoft Store distribution

[한국어](msix-store.md) · English

PPM for Windows is distributed as a Microsoft Store-signed MSIX package. It runs as an x64 Qt Widgets desktop app on Windows 10 version 2004 (build 19041) or later. Project and export files use locations selected by the user. The installed application directory is read-only.

## Package identity and version

Store mode reads the exact package identity name, publisher, and publisher display name from Microsoft Partner Center. The executable displays **Project Planning Manager** and credits developer **jhoon-dev** under the MIT License. The package identity is also used to deliver updates and retain settings and recovery data.

Use the version in `packaging/msix/version.txt` for the Windows package, executable, About dialog, and update screen. `PPM_MSIX_VERSION` can set the same four-part value when configuring CMake. The packager checks the executable's actual version resource. Store updates use a higher version and retain the existing Name and Publisher.

## Packaging and validation

- `python scripts/package-msix.py` creates an unsigned development MSIX under `build/msix-development`. Its separate identity and development OID let CI test installation, upgrades, recovery, and removal.
- `python scripts/package-msix.py --mode store --identity <identity.json>` creates the Store upload input under `build/msix-store-upload`. Microsoft signs the package for user distribution after certification.
- MakeAppx and independent archive checks verify the manifest, inventory, and SHA-256 hashes. The package contains the Qt runtime, including Qt Print Support, and third-party license notices.
- The Store payload excludes internal test probes and development certificates. Public CI artifacts contain validation logs, screenshots, and structured results. Use the [submission checklist](store/submission-checklist.en.md) for Store-specific review and validation steps.

MSIX settings and automatic recovery data are stored in the package's LocalState folder. An update retains that state. Normal removal deletes the package state. Files saved elsewhere remain under the user's control. Concurrent access to the same source file is governed by document locks and external-change detection.

[MSIX package requirements](https://learn.microsoft.com/en-us/windows/apps/publish/publish-your-app/msix/app-package-requirements) · [MakeAppx](https://learn.microsoft.com/en-us/windows/msix/package/create-app-package-with-makeappx-tool) · [Unsigned development packages](https://learn.microsoft.com/en-us/windows/msix/package/unsigned-package)
