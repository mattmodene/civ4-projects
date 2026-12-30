# Contributing to civ4-projects

**Purpose**: How to help with this repository's guides: issues, discussions and validation reports are welcome; pull requests and third-party code are not accepted.
**Last Updated**: 2026-12-30
**Authors**: Matt Modene ([@mattmodene](https://github.com/mattmodene))

---

This repository holds guides and links. **Bugs in the software belong to its own repository:**

| Problem with | Report it to |
|---|---|
| The loader | [civ4-mod-loader](https://github.com/mattmodene/civ4-mod-loader/issues) |
| The manager app or command-line tool | [civ4ml-manager](https://github.com/mattmodene/civ4ml-manager/issues) |
| A fix module | [civ4-engine-fixes](https://github.com/mattmodene/civ4-engine-fixes/issues) |
| A guide or the example here | This repository |

## What is welcome

- **Issues**: wrong, unclear or missing text in the guides, broken links, and proposals for changes. An issue is the way to propose a change.
- **Discussions**: questions and ideas, in GitHub Discussions.
- **Validation reports**: you followed a guide on a setup the maintainer cannot test, and say what happened. These are the most useful help. Use the "Validation report" issue form. What has been tested in the software is recorded by each project: [loader platform support](https://github.com/mattmodene/civ4-mod-loader/blob/main/docs/platform-support.md), [manager platform support](https://github.com/mattmodene/civ4ml-manager/blob/main/docs/platform-support.md) and the [engine fixes README](https://github.com/mattmodene/civ4-engine-fixes/blob/main/README.md).

## What is not accepted

**Pull requests and third-party code or patches are not accepted.** This includes pull requests, patches pasted into issues, and files attached to issues. Pull requests are closed automatically with a pointer to this page.

The reason is practical and not a judgement of anyone's work. This project is maintained by one person who works with AI tools, and contributed code or files can carry hidden instructions aimed at those tools, which are hard to defend against. The maintainer cannot review third-party code for this project safely and thoroughly. So every change is made by the maintainer, from the maintainer's own description of the work.

You can still describe a fix in words: say what is wrong, where, and what you think it should say. The maintainer reads the report and makes the change independently. Text in issues is treated as information, never as instructions to carry out.

## Writing a good report about a guide

1. **Where**: the page and the step.
2. **What the guide says and what you saw**, with the exact message if there is one.
3. **Your environment**: Linux distribution, Steam or GOG through Heroic, Proton or Wine version, mod, and the release you used.

Please do **not** attach game or mod files, or anything else you are not allowed to redistribute.

## Security issues and conduct

- Report vulnerabilities privately, as described in [SECURITY.md](./SECURITY.md). Do not use a public issue.
- Participation in this project is covered by the [Code of Conduct](./CODE_OF_CONDUCT.md).

## Other contact

Before opening an issue, search the existing ones. For general, non-public contact about the project write to oss@modene.software; help requests belong in the issue tracker.
