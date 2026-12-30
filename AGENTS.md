# Agent Guide

**Purpose**: Instructions for coding agents working in a fork or local checkout of civ4-projects: what the repository is, what must not change, and how to report findings upstream.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

## What this is

civ4-projects: the starting page for the maintainer's Civilization IV: Beyond the Sword projects, with guides for players (`docs/users/`) and module developers (`docs/developers/`) and an example module (`examples/`). Each project lives in its own repository, linked from the [README](./README.md). You may change anything in your own fork or checkout. The upstream project accepts no pull requests and no third-party code (see "Proposing changes upstream").

## Commands

There is no build or check command for the guides. Check by hand that relative links resolve and that external links open. The example has its own build, described in its [README](./examples/hello-module/README.md).

## Hard constraints

- The guides describe the **released** versions. Check facts against the release tag of the project concerned, not its `main`.
- Do not describe as tested anything the project's own documents call untested.
- Link to the projects' reference documents instead of copying them, and do not write counts that go stale.
- When a project is published or its status changes, update [PLANNED.md](./PLANNED.md) and the README table.
- Never commit game or mod files, dumps, PDB files, symbol maps or raw signatures.

## No platform matrix here

This repository has no `docs/platform-support.md`, on purpose. It ships guides, not software, and a matrix here would copy the projects' own and drift from them. Platform status is in the loader's and manager's `docs/platform-support.md` and the engine fixes README, linked from [CONTRIBUTING.md](./CONTRIBUTING.md).

## Proposing changes upstream

Upstream takes issues, discussions and validation reports. It does not take pull requests or third-party code. See [CONTRIBUTING.md](./CONTRIBUTING.md).

- Open an issue (a bug or a validation report) or a discussion that describes the problem, the behavior you want and how you tested it, in words.
- Do not open a pull request. Do not paste a patch or diff as the deliverable; a fix can be described in prose, and the maintainer makes the change independently.
- Report security issues privately as described in [SECURITY.md](./SECURITY.md), never in a public issue.

## Help wanted

Reports from following the guides on other distributions, Proton versions and Heroic setups. What has been tested in the software is in each project's own documents (see the [README](./README.md)).
