# Microsoft Store submission checklist

[한국어](submission-checklist.md) · English

Project Planning Manager is published as a free Windows x64 app under Microsoft Store product `9N0PRBD80X6B`. The Store assigns the package identity. Use the identity currently displayed in Partner Center for every update. The [Korean checklist](submission-checklist.md) includes historical submissions and verification records.

## Build the Store package

1. Build the Release configuration with Qt 6.8.3 MinGW and CMake/Ninja on Windows x64. See the [build instructions (Korean)](../development.md).
2. Copy `packaging/msix/store-identity.template.json` to `build/store-identity.json` and fill in the four fields from Partner Center. Match case, whitespace, and punctuation exactly.
3. Prepare the SDK packaging tools and build the Store upload input.

```powershell
python scripts/setup-msix-tools.py
python scripts/package-msix.py --mode store --identity build/store-identity.json
```

Confirm that the provenance JSON reports Store mode, the supplied Store identity, the source revision, SHA-256, and no test probe. Verify the manifest matches Partner Center and that the executable and MSIX versions agree. For an update, use a higher package version with the fourth component set to `0`.

## Check the release

- Run Windows App Certification Kit on the Store-identity package and retain the original results. MakeAppx and archive checks cover separate packaging requirements.
- On a target Windows PC, test installation, startup, project save and reopen, recovery, update, and removal. Test the minimum supported version if it is part of the release scope.
- Verify that normal removal clears package settings and recovery data while separately saved documents remain accessible.
- Review the [Korean](listing.ko.md) and [English](listing.en.md) Store copy and both privacy notices. Use real application screenshots and the release assets. [Korean legal page](https://jhoon-dev.github.io/project-planning-manager/) · [English legal page](https://jhoon-dev.github.io/project-planning-manager/en/)
- Verify the bundled license notices and runtime redistribution terms. Use copies when testing file exchange with real project data.

## Submit in Partner Center

Review availability, price, rating, category, properties, and both Store listings. Upload the `.msix` generated in Store mode and use the `runFullTrust` explanation in the [listing](listing.ko.md). Resolve validation warnings, preview the product page, and submit for certification. Check Store visibility after certification and publishing.

For internal lifecycle testing, `scripts/check-msix-lifecycle.ps1` uses two versions of a development package with an included probe. It checks the installed identity, save and reopen, update, recovery, and removal on the CI runner. The validation logs and captures are stored as CI artifacts.

[Store packaging requirements](https://learn.microsoft.com/en-us/windows/apps/publish/publish-your-app/msix/app-package-requirements) · [Package identity](https://learn.microsoft.com/en-us/windows/apps/publish/view-app-identity-details) · [Store screenshots](https://learn.microsoft.com/en-us/windows/apps/publish/publish-your-app/screenshots-and-images)
