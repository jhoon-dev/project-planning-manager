# Mac App Store and TestFlight distribution

[한국어](mac-app-store.md) · English

Project Planning Manager uses App Store Connect app ID `6829387727` and bundle ID `app.toolmoa.ppm`. Developer credit is **jhoon-dev**. Use [GitHub Issues](https://github.com/jhoon-dev/project-planning-manager/issues) for the support URL and the [public privacy policy and legal notices](https://jhoon-dev.github.io/project-planning-manager/en/) for the privacy URL. As of November 27, 2026, build `0.2.0 (9)` was available in the internal PPM Mac QA TestFlight group. The first public macOS release is being prepared.

## Prepare and sign a build

1. Run **Mac App Store preparation** for the source revision. The workflow verifies the pinned Qt 6.8.3 archive, builds App Store-compliant universal Qt for arm64 and x86-64, runs regression checks, and builds an unsigned staged `PPM.app`. It includes the pinned offline Java 21 MPP reader and verifies its manifest.
2. Use the version from `packaging/msix/version.txt`, omitting the final `.0` for macOS. For example, Windows `1.0.9.0` corresponds to macOS `1.0.9`. Increment the Apple build number for each upload.
3. Run **Mac App Store signing and upload** with the successful preparation run ID. Signing verifies the correct team, bundle ID, profile validity, certificate match, helper entitlements, payload permissions, and Apple package validation. The workflow accepts narrowly scoped signing-only changes after preparation. Prepare the app again after source, resource, dependency, or build changes.

For internal TestFlight testing select `upload=true`, `testflight=true`, and `external_folders_verified=false`. For public distribution, verify external folder access on a real Mac before selecting `external_folders_verified`. Uploading a build and submitting it for App Review are separate actions.

## Check file access on a Mac

- Allow a folder outside the app container. Save, close, relaunch, reopen, and edit a project there. Include paths with spaces and Korean characters.
- Open a workspace referencing another folder, export PDF/XLSX reports, and test XML/XER exchange.
- Cancel a folder selection and verify that the document, files, and edits remain intact. Relaunch and verify access restored from the app-scoped bookmark. When access has expired or the folder has moved, verify that selecting the folder again restores access.

The automated sandbox check uses a separate signed test app. For final review, use the distributed TestFlight or signed Store build and keep the manual QA result.

## Signing configuration

The signing workflow reads these [GitHub Actions secrets](https://github.com/jhoon-dev/project-planning-manager/settings/secrets/actions).

| Secret | Purpose |
| --- | --- |
| `MAC_APP_STORE_CERTIFICATES_P12_BASE64` | Application and installer distribution certificates and their private keys |
| `MAC_APP_STORE_CERTIFICATES_PASSWORD` | P12 export password |
| `MAC_APP_STORE_PROVISION_PROFILE_BASE64` | App Store distribution profile for `app.toolmoa.ppm` |
| `APP_STORE_CONNECT_API_KEY_ID` | App Store Connect team API key ID |
| `APP_STORE_CONNECT_API_ISSUER_ID` | API issuer UUID |
| `APP_STORE_CONNECT_API_PRIVATE_KEY` | PEM contents of the App Store Connect `.p8` key |

The signing job creates the private files and a temporary keychain on the runner and removes them after signing. The signed public provisioning profile inside the app is readable by ordinary users. Keep private keys and passwords out of source control and artifacts.

## App Store Connect metadata

Use the privacy URL under **App Privacy**. Set the support and marketing URLs in the macOS version's product page metadata. Review both the release copy and review notes alongside the build and real screenshots. Public listing changes are released with the applicable app version. [Apple App Privacy](https://developer.apple.com/help/app-store-connect/manage-app-information/manage-app-privacy/) · [Build uploads](https://developer.apple.com/help/app-store-connect/manage-builds/upload-builds) · [App Sandbox file access](https://developer.apple.com/documentation/security/accessing-files-from-the-macos-app-sandbox)
