# Monitor Monitor

Project documentation site for Monitor Monitor, an Arduino-powered screen-distance reminder.
Independent Design Challenge 2, University of Colorado Boulder, 2026. Designed by David McConnell.

Plain HTML and CSS with one small script. No framework or build step.

## Folder structure

```
index.html
styles.css
script.js                 marks missing image/video slots as placeholders
assets/images/process/    progress photos
assets/images/final/      finished product photos
assets/images/idc1/       IDC1 vs IDC2 comparison photos
assets/images/cad/        renders made from the STL files
assets/video/             demonstration video
files/code/MonitorMonitor/MonitorMonitor.ino
files/models/             V2 enclosure STLs (and v1/ for the first version)
```

## Adding photos and video

Every image slot already points to a file name. Save the photo with that exact name and it appears on the page. Slots with no file yet are hidden, and the video section stays hidden until the video file exists. To see the empty slots as labeled gray boxes while checking, change `data-placeholders="hide"` to `"show"` on the `<html>` tag.

| Slot | File |
|---|---|
| Hero | `assets/images/final/final-hero.jpg` |
| IDC1 nightlight | `assets/images/idc1/idc1-nightlight.jpg` |
| IDC2 at the same angle | `assets/images/idc1/idc2-comparison.jpg` |
| Progress 1 | `assets/images/process/circuit-prototype.jpg` |
| Progress 2 | `assets/images/process/integrated-prototype.jpg` |
| Progress 3 | `assets/images/process/component-layout.jpg` |
| Progress 4 | `assets/images/process/enclosure-printing.jpg` |
| Inside of base | `assets/images/process/enclosure-inside.jpg` |
| Soldered circuit | `assets/images/process/soldered-circuit.jpg` |
| Final, front | `assets/images/final/final-front.jpg` |
| Final, top | `assets/images/final/final-top.jpg` |
| Video | `assets/video/monitor-monitor-demo.mp4` |
| Video poster (optional) | `assets/video/demo-poster.jpg` |

Keep photos around 2000 px on the long side and under 1 MB each. GitHub rejects files over 100 MB, so compress the video (H.264 MP4, 1080p). If it is still too large, upload it to YouTube or Vimeo as unlisted and replace the `<video>` element in `index.html` with the embed code.

## Previewing locally

```bash
python3 -m http.server 8000
```

Then open http://localhost:8000.

## Publishing with GitHub Pages

1. Create a new public repository on GitHub, for example `monitor-monitor`.
2. Upload the contents of this folder to the repository root. You can drag the files into the GitHub web page ("Add file" > "Upload files") or push with git:
   ```bash
   git init
   git add .
   git commit -m "Monitor Monitor project page"
   git branch -M main
   git remote add origin https://github.com/YOUR-USERNAME/monitor-monitor.git
   git push -u origin main
   ```
3. In the repository, go to **Settings > Pages**.
4. Under **Build and deployment**, set Source to **Deploy from a branch**, branch **main**, folder **/ (root)**, and save.
5. After a minute or two the site is live at `https://YOUR-USERNAME.github.io/monitor-monitor/`.

All paths are relative, so the site works under the repository URL without changes.
