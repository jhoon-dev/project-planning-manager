# Mac App Store 배포 구성

한국어 · [English](mac-app-store.en.md)

2026-11-27: `0.2.0 (9)`를 App Store Connect에 업로드하고 기존 내부 그룹 `PPM Mac QA`에 배포해 **테스트 중** 상태를 확인했다. 한국어 테스트 안내도 저장했다. 앱 소스는 `cec4d94470331158969d17802f27fa99c08c65c7`, 서명 도구는 `5e3007660e6622d11c499319525e94bf51ef1e58`이다. [준비 작업](https://github.com/jhoon-dev/project-planning-manager/actions/runs/45930753078)의 회귀 269개와 샌드박스·MPP 파일 검증, [서명·업로드 작업](https://github.com/jhoon-dev/project-planning-manager/actions/runs/45936587980)의 패키징 계약 19개·보조 실행 파일 3개의 상속 서명·payload 권한·Apple 유효성 검사를 통과했다. pkg SHA-256은 `5b1e312bfae09357cf08e7b398f4bae77654ba478a5098aec830a6a4172658e0`이다. 실제 Mac의 외부 폴더 승인·취소·재실행 검증은 TestFlight에서 진행하며, 정식 App Review는 제출하지 않았다.

전용 앱은 **Project Planning Manager**, Apple 앱 ID `6829387727`, Bundle ID `app.toolmoa.ppm`, 팀 `V6445K474Q`다. 무료·지원 가능한 모든 국가에 출시한다. 다른 앱의 기록·서명 자료를 임의로 가져오지 않는다.

개발자는 `jhoon-dev`이며 표시 이름은 `Project Planning Manager`다. Apple 팀·인증서의 법적 소유자 이름과 개발자 핸들은 구분한다. 스토어 등록에는 [GitHub Issues](https://github.com/jhoon-dev/project-planning-manager/issues)와 [개인정보 처리방침 및 법적 안내](https://jhoon-dev.github.io/project-planning-manager/) URL을 사용한다.

## 준비와 실제 제출

`Mac App Store preparation`은 Qt 6.8.3 공식 qtbase archive와 고정 SHA-256을 확인하고 `-feature-appstore-compliant` universal arm64/x86_64 Qt를 사용한다. 네이티브 회귀·실제 Mac 화면·별도 서명된 sandbox 검증 앱을 실행한 다음 미서명 `PPM.app` 개발 번들을 만든다. build_number 입력은 Apple CFBundleVersion이며 업로드마다 증가시킨다. 앱 버전은 Windows와 함께 `packaging/msix/version.txt`를 기준으로 삼는다. Apple의 세 자리 버전 형식에 맞춰 마지막 `.0`을 제외하므로 Windows `1.0.9.0`은 Mac `1.0.9`가 된다. 다음 릴리스에서는 이 파일만 변경하고 Apple 빌드 번호는 별도로 증가시킨다.

MPP 읽기에 필요한 고정 버전 Java 21과 오프라인 reader를 빌드·회귀 전에 준비하고 앱에 포함한다. 서명 단계는 내장 Mach-O 실행 파일에 `com.apple.security.app-sandbox`와 `com.apple.security.inherit`만 부여한 뒤 실제 서명 결과를 대조한다. 라이브러리에는 보조 도구용 entitlement를 넣지 않는다.
최종 앱은 CMake 설치 규칙으로 별도 staging 디렉터리에 만들며, 앱 내부 reader의 manifest·파일 해시를 준비와 서명 단계에서 각각 확인한다. reader가 누락된 준비 산출물은 서명 단계에서 거절한다.

`Mac App Store signing and upload`는 **같은 커밋의 성공한 preparation run ID**를 받는다. 임시 키체인에서 앱·설치기 배포 인증서를 선택하고, 정확한 팀·Bundle ID·유효기간·인증서가 일치하는 App Store 프로파일을 검사한다. 내장 Mach-O/framework부터 앱 순서로 서명하고 최종 entitlement·pkg 서명·Apple altool validation을 확인한다. output은 서명된 앱 zip, pkg와 비밀 값을 제외한 상태·검증 결과다. 빌드 업로드는 App Store 심사 제출과 별개다.

서명 도구만 보정하는 경우에는 준비 커밋 이후의 선형 이력도 허용한다. 변경 파일은 서명 스크립트·그 테스트·서명 workflow·이 문서의 네 경로로 제한하며, 앱 소스·CMake·리소스·준비 workflow·의존성 변경은 다시 준비해야 한다. 앱 소스와 서명 도구의 커밋을 각각 기록한다. 내장 Mach-O 실행 파일은 서명 전에 모든 사용자의 실행 비트를 복원하고, 실제 서명 entitlement와 최종 payload 권한을 검사한다. Java 라이선스의 앱 내부 상대 링크는 허용하되, 링크 체인을 따라 앱 밖으로 나가거나 순환하는 압축 항목은 거절한다.

기본값은 업로드하지 않는다. 외부 폴더 승인·취소·재실행 bookmark 접근을 실제 Mac에서 확인한 경우에만 `external_folders_verified`를 선택한다. 정식 배포 목적의 upload는 이 확인 없이 요청하면 실패한다. 컨테이너 자동 검증 성공을 외부 폴더 검증으로 취급하지 않는다.

TestFlight로 실제 Mac QA를 먼저 수행할 때는 `upload=true`, `testflight=true`, `external_folders_verified=false`를 사용한다. 이 경로도 동일 소스·App Store Qt·서명 sandbox·payload 권한·Apple 검증을 모두 요구하며, 상태 파일에는 베타 목적과 수동 검증 미완료를 그대로 기록한다. TestFlight 업로드는 테스터의 실행·테스트 통과나 정식 심사 제출을 뜻하지 않는다. 실제 Mac에서 폴더 승인·취소·재실행 후 접근, 프로젝트 저장·열기와 보고서 출력을 확인한 뒤 정식 App Review를 제출한다.

## 앱의 sandbox 파일 접근

Mac Store 구성에만 `NSOpenPanel` 폴더 선택과 app-scoped bookmark 저장·시작 시 복원·stale 갱신을 포함한다. 실제 sandbox entitlement가 활성인 프로세스에서만 동작한다. 프로젝트 저장/열기, workspace와 참조 프로젝트, XML/XER 교환, 보고서 출력의 부모 폴더를 먼저 승인받고 worker에서도 GUI 스레드로 승인 요청을 전달한다. 폴더를 취소하면 해당 작업을 중단한다. scope는 비동기 파일 작업을 위해 앱 종료까지 유지하고 종료 시 반환한다.

앱 컨테이너와 앱 전용 임시 위치에는 별도 폴더 승인을 요구하지 않는다. 북마크는 컨테이너의 `mac-sandbox-folders.ini`에 저장한다. Windows 및 일반 Mac 배포판은 이 권한 흐름을 사용하지 않는다. Mac Store는 App Store 업데이트를 사용하고 자체 HTTP 버전 확인·Windows 설치기 다운로드를 실행하지 않는다.

`check-mac-sandbox.py`는 별도 ad-hoc 서명 검증 앱으로 실제 sandbox 활성 여부, 미선택 외부 파일 쓰기 거부, 프로세스 재시작 후 프로젝트·잠금·workspace·복구·설정·PDF/XLSX·XML/XER를 검사한다. 이 검증 앱은 제품 번들에 포함하지 않는다.

## 이 저장소에 설정할 GitHub Actions Secrets

[Repository Secrets 설정](https://github.com/jhoon-dev/JOBS/settings/secrets/actions)에서 다음 여섯 항목을 만든다. 비밀번호·인증서 private key·API private key는 채팅·소스·artifact에 넣지 않는다.

| 이름 | 값 |
|---|---|
| `MAC_APP_STORE_CERTIFICATES_P12_BASE64` | Mac App Store 앱/설치기 배포 인증서와 각각의 private key를 함께 내보낸 P12의 base64. 앱은 Apple Distribution 또는 3rd Party Mac Developer Application, 설치기는 3rd Party Mac Developer Installer identity가 필요하다. Developer ID 배포 인증서를 대신 쓰지 않는다. |
| `MAC_APP_STORE_CERTIFICATES_PASSWORD` | 해당 P12의 내보내기 비밀번호 |
| `MAC_APP_STORE_PROVISION_PROFILE_BASE64` | 정확히 app.toolmoa.ppm용 Mac App Store 배포 프로파일의 base64. development/ad-hoc/와일드카드 프로파일은 거부한다. |
| `APP_STORE_CONNECT_API_KEY_ID` | 업로드 권한이 있는 App Store Connect 팀 API key의 10자리 ID |
| `APP_STORE_CONNECT_API_ISSUER_ID` | 해당 팀 API key의 issuer UUID |
| `APP_STORE_CONNECT_API_PRIVATE_KEY` | AuthKey_…p8의 PEM 원문(줄바꿈 포함) |

Actions는 비밀 값을 환경 변수로 전달한다. P12·프로파일·p8은 runner 임시 폴더에 제한된 권한으로 만들며, 키체인과 임시 private key는 작업 후 제거한다. 인증서 생성이나 기존 다른 앱의 private key 접근은 자동으로 수행하지 않는다. 서명 자료가 없으면 계정 소유자가 먼저 Apple 인증서·프로파일과 API key를 준비해야 한다.

## 외부 폴더 수동 검증

서명된 빌드를 테스트 가능한 Mac에서 실행하여 컨테이너 밖의 한국어/공백 경로에 새 프로젝트 저장·종료·재실행·재열기·수정 저장을 확인한다. 다른 폴더의 프로젝트를 참조하는 workspace 열기, PDF/XLSX 출력과 XML/XER 교환도 확인한다. 폴더 선택을 취소한 경우 기존 파일과 편집 내용이 유지되어야 한다. 폴더 이동·북마크 복원 실패 시 재승인으로 정상 동작하는지도 확인한다. 실제 결과를 기록하기 전에는 upload를 실행하지 않는다.

## 배포 패키지 파일 권한 · 2026-11-02

Apple 검증 실행 `41294032759`는 설치된 앱의 일부 파일을 root 사용자만 읽을 수 있다는 409 오류로 실패했다. 앱에 포함되는 서명된 공개 프로비저닝 프로파일을 `0600`으로 쓰던 처리를 `0644`로 수정했다. P12와 App Store Connect private key는 앱 외부 임시 경로의 `0600`, 작업 디렉터리는 `0700`을 유지한다.

최종 앱 서명 이후 `productbuild` 전에 앱 루트·디렉터리·파일의 모든 사용자 읽기/탐색 권한과 실행 파일의 실행 권한을 검사한다. 내부 framework 심볼릭 링크는 보존하며 실제 대상의 권한을 검사한다. 권한이 제한된 payload는 상대 경로와 mode를 표시하고 패키징 전에 중단한다. 이 검사를 통과한 서명 산출물에는 `payload_permissions_verified=true`를 기록한다. POSIX 파일 권한 회귀는 Mac 서명 runner에서 실제 파일과 링크로 검사한다.

## 현재 스토어 초안

2026-11-01: 사용자 요청으로 기존 Apple 앱 `6829146371`은 모든 국가에서 판매를 해제한 뒤 삭제했다. 신규 앱 `6829387727`, SKU `PPM-MAC-20261101`, Bundle ID `app.toolmoa.ppm`을 생성했다. 소개와 실제 Mac 스크린샷, 심사 연락처가 저장됐고 로그인은 필요하지 않다. 무료·175개 국가 및 향후 국가 제공, 4세 이상 등급을 확인했다. 개인정보 처리방침 URL과 ‘데이터가 수집되지 않음’ 답변도 게시됐다.

계정 소유자 승인 후 PPM 전용 앱/설치기 배포 인증서와 정확한 Bundle ID의 App Store 프로파일, Developer 권한 API 키를 발급해 위 Secrets 6개에 등록했다. API 팀 키는 팀 전체 앱에 권한이 있으나 이 저장소는 PPM만 처리한다. private key와 비밀번호는 저장소 및 공개 artifact에 포함하지 않는다. 실제 Mac의 외부 폴더 승인·취소·재실행 검증은 아직 미완료이므로 서명·Apple 유효성 검사까지만 실행하고 업로드 및 심사 제출은 보류한다.

preparation artifact에는 앱과 별도 Sandbox 검증의 `status.json`이 함께 있다. 서명 단계는 유일한 `PPM-unsigned-universal.app.zip`과 같은 디렉터리의 상태 파일만 읽으며, 다른 검증 상태 파일을 앱의 출처 확인에 사용하지 않는다.

공식 참고: [Apple 파일 접근](https://developer.apple.com/documentation/security/accessing-files-from-the-macos-app-sandbox), [배포 서명](https://developer.apple.com/documentation/xcode/creating-distribution-signed-code-for-the-mac/), [앱 빌드 업로드](https://developer.apple.com/help/app-store-connect/manage-builds/upload-builds), [altool 옵션](https://help.apple.com/asc/appsaltool/en.lproj/static.html), [Qt 배포 도구](https://doc.qt.io/qt-6.8/macos-deployment.html).


## Windows에서 인증서 준비

Mac 없이도 `scripts/prepare-apple-signing.py`로 CSR을 준비할 수 있다. `cryptography==50.0.2`가 설치된 Python과 PowerShell 7이 필요하다. `init`은 `build/apple-signing-private`에 암호화된 키·내보내기 비밀번호를 보관하고 현재 Windows 사용자·SYSTEM·Administrators만 접근하도록 제한한다. 이미 생성된 키를 덮어쓰지 않는다. 공개 CSR 두 개는 `build/apple-signing-requests`에 저장한다.

Apple Developer Certificates에서 앱용 Apple Distribution과 설치기용 Mac Installer Distribution을 선택하고 각각 `PPM-application.certSigningRequest`, `PPM-installer.certSigningRequest`를 올려 공개 `.cer` 파일을 발급받는다. 새 보안 자격증명의 최종 발급은 계정 소유자가 확인한다. `assemble --application-certificate <앱.cer> --installer-certificate <설치기.cer>`는 키·팀·종류·만료를 검사하고 Windows 임시 키 저장소만 사용하여 두 인증서와 키를 합친 P12 및 base64 파일을 같은 보호 폴더에 만든다.

Apple Developer Profiles에서 macOS App Store 배포 프로파일을 새로 만들고 정확히 `app.toolmoa.ppm` App ID와 앱 배포 인증서를 지정한다. 다운로드한 프로파일과 위 P12, 해당 비밀번호 및 App Store Connect API 키를 이 저장소 Secrets 6개에 등록한다. private key·비밀번호는 채팅에 붙여 넣지 않는다.
