# eblaGram website

Static landing page for the eblaGram desktop project.

## Preview locally

Open `index.html` in a browser, or run a local static server from this directory:

```bash
python -m http.server 8080
```

Then visit http://localhost:8080.

## Publish with GitHub Pages

In the repository settings, open **Pages** and select **Deploy from a branch** → **feature/eblagram-ci** → **/website**. Save the settings. The site will then be available at the repository's GitHub Pages URL.

The download button points to the eblaGram Windows Actions workflow because the current CI publishes temporary build artifacts rather than a permanent public installer URL. Build artifacts are available for 14 days after a successful run.

The page intentionally describes the current project as experimental and does not claim that unverified capabilities are production-ready.