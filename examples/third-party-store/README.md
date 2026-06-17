# Example Third-party AINAS ZPK Store

This directory is a sample source repository layout for third-party ZPK apps.

It demonstrates how a community maintainer could publish an app source that an AINAS app store can read.

> This is a proposal-style example. Adjust fields to match the actual ZPK and app store implementation.

## Files

- `store.json`: source index
- `apps/hello-world/app.json`: app manifest
- `apps/hello-world/README.md`: app page

## Example Source URL

If this directory is hosted at the root of a GitHub repository, users can add:

```text
https://raw.githubusercontent.com/<owner>/<repo>/main/store.json
```

If it is hosted under this repository path, the real raw URL should include the directory:

```text
https://raw.githubusercontent.com/<owner>/<repo>/main/examples/third-party-store/store.json
```

