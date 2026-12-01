# Project Planning Manager (PPM)

[한국어](README.md) · English

Project Planning Manager is a desktop scheduling app for project managers who also coordinate schedules on equipment installation and automation projects. Review this week's progress and remaining work, see how completion dates and overlapping assignments have changed, and prepare adjustments and meeting materials for the following week.

Windows and macOS · C++20 and Qt 6.8 · In development. The core workflow uses local `.ppm` project files and works without an account or server.

## Weekly update workflow

1. Enter tasks, durations, dependencies, working calendars, and resources. Calculate the schedule and set a baseline.
2. In **Weekly Update**, report actual and remaining durations as of the status date. Tasks without a report are marked as having an unknown start status.
3. In **Compare Results**, review finish dates and the sources of delay across the baseline, current plan, and progress forecast.
4. Review overloaded resources and compare adjustment options. Apply a selected option with a reason.
5. Export the meeting schedule as a PDF and save the project for next week. Saving a project and calculating its schedule are separate actions.

[Weekly update guide (Korean)](docs/weekly-update.md) · [First users and workflow scope (Korean)](docs/planning/20-first-user-weekly-update.md) · [Build instructions (Korean)](docs/development.md)

The application has passed automated checks on synthetic projects and expert UI review. Testing with working project managers is pending. The [30-case pilot plan (Korean)](docs/planning/22-weekly-pm-pilot.md) covers the weekly update workflow from entering progress to reopening a saved project. Initial planning, baseline creation, and replacement of Microsoft Project or Primavera require separate validation.

## Features and project status

PPM provides a task table, WBS, Gantt chart, baseline and progress history, remaining-work forecasts, resource assignments and overload comparisons, schedule printing, XLSX/PDF export, and automatic recovery. The linked documentation describes the supported scope and limitations for each feature.

The long-term goal is to support professional scheduling workflows comparable to Microsoft Project and Primavera. The current priority is to validate the weekly workflow with working project managers.

## Documentation

- [Baselines and progress (Korean)](docs/baseline-progress.md) · [Resources and leveling (Korean)](docs/resources-leveling.md)
- [Meeting schedules (Korean)](docs/schedule-printing.md) · [Automatic recovery (Korean)](docs/recovery-undo.md)
- [Project XML (Korean)](docs/project-xml.md) · [MPP import (Korean)](docs/mpp-import.md) · [Primavera XER (Korean)](docs/primavera-xer.md)
- [Build and verification (Korean)](docs/development.md) · [Product requirements (Korean)](docs/planning/01-product-prd.md) · [Roadmap (Korean)](docs/planning/06-roadmap.md)
- [Implementation and format overview (Korean)](docs/implementation-overview.md) · [PPM identifier migration (Korean)](docs/ppm-identity-migration.md)
- [Distribution documentation in Korean and English](docs/store/README.md)

Developer **jhoon-dev** · [Support and bug reports](https://github.com/jhoon-dev/project-planning-manager/issues) · [Privacy policy and legal notices](https://jhoon-dev.github.io/project-planning-manager/en/) · [MIT License](LICENSE)

Windows is available through the [Microsoft Store](https://apps.microsoft.com/detail/9N0PRBD80X6B). macOS builds are available to internal TestFlight testers. The first public Mac App Store version has yet to be submitted for review. [Mac distribution guide](docs/store/mac-app-store.en.md)
