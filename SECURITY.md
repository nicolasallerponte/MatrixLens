# Security Policy

## Supported Versions

| Version               | Supported      |
| --------------------- | -------------- |
| `main` (latest)       | ✅             |
| Older tagged releases | ⚠️ Best effort |

## Reporting a Vulnerability

**Please do not report security vulnerabilities through public GitHub issues.**

If you discover a security vulnerability in MatrixLens, please report it responsibly:

1. **Open a [GitHub Security Advisory](https://github.com/nicolasallerponte/MatrixLens/security/advisories/new)** — this is the preferred channel and keeps the report private until a fix is available.

2. Alternatively, contact the maintainer **[@nicolasallerponte](https://github.com/nicolasallerponte)** directly via GitHub.

### What to include in your report

- A description of the vulnerability and its potential impact
- Steps to reproduce or proof-of-concept code
- The component affected (C engine, API server, or dashboard)
- Any suggested mitigation if you have one

## What to expect

- **Acknowledgement** within 48 hours of receiving the report
- **Status update** within 7 days with an assessment of the severity and a remediation timeline
- **Credit** in the release notes if you wish to be acknowledged (your preference)

## Scope

This project runs locally as a developer tool — the API server binds to `127.0.0.1` by default and is not intended to be exposed to untrusted networks. Security considerations that are in scope include:

- **C engine** — buffer overflows, integer overflows, unsafe memory operations
- **API server** — command injection via query parameters, path traversal in static file serving
- **Dependency vulnerabilities** — known CVEs in `fastapi`, `uvicorn`, or `chart.js`

Out of scope: vulnerabilities that require the user to intentionally expose the service to untrusted networks beyond its intended local use.

## Disclosure Policy

MatrixLens follows a **coordinated disclosure** model. We ask that you give us a reasonable amount of time to fix the issue before any public disclosure.
