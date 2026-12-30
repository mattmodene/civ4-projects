# Security Policy

**Purpose**: How to report a vulnerability that concerns this repository, and where to report one in the software it describes.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

## Supported versions

This repository holds documentation and an example. It has no releases. Only the current content of `main` is maintained.

A vulnerability in the loader, the manager or a module belongs to the project that ships it: follow the `SECURITY.md` of [civ4-mod-loader](https://github.com/mattmodene/civ4-mod-loader/blob/main/SECURITY.md), [civ4ml-manager](https://github.com/mattmodene/civ4ml-manager/blob/main/SECURITY.md) or [civ4-engine-fixes](https://github.com/mattmodene/civ4-engine-fixes/blob/main/SECURITY.md).

## Reporting a vulnerability

Please report privately:

1. Use GitHub's private vulnerability reporting: open <https://github.com/mattmodene/civ4-projects/security/advisories/new> (Security tab, "Report a vulnerability").
2. Or email security@modene.software with "civ4-projects security" in the subject.

Do not put details, proofs of concept or file contents in a public issue or Discussion. If you cannot use either channel, open an issue that says only that you have a security report.

Include the page or file concerned and a minimal reproducing input where one exists. Expect an acknowledgement within a week; this is a single-maintainer project, so fix times vary.

## What is in scope

- Instructions in the guides that would lead a reader to do something unsafe.
- The example module and its build files under [examples/](./examples/).

## Out of scope

- Vulnerabilities in third-party software this project runs on or alongside.
- Findings that need an attacker who already runs as the same user, or who already controls a file or setting the user chose to create.
- The loader, the manager and the modules themselves (report them to their projects).
