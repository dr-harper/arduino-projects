# Images

Photos and GIFs for the main [README](../../README.md). Each project has a commented-out slot under its heading, so a missing image never shows as a broken icon.

## Adding one

1. Save the file here, named after the project's folder: `night_light.jpg`, `led_grid.gif` and so on.
2. In the main README, delete the `<!-- Photo slot: … -->` line above the slot and uncomment the `<p align="center"><img …></p>` line below it.
3. Check the `alt` text still describes what the picture shows.

## Format

| Kind | Format | Size | Notes |
|------|--------|------|-------|
| Photo | `.jpg` | About 1200px wide, under 300 KB | Landscape, 4:3. Shown at 480px wide, so keep the subject large in the frame |
| Motion | `.gif` | 480px wide, under 3 MB | A loop of 4 to 8 seconds. LEDs read best filmed in a dim room with the exposure turned down |
| Screen capture | `.png` | Whole multiples of the screen's pixels | Scale with nearest-neighbour so pixels stay sharp |
| Hero | `hero.jpg` | About 1600px wide, under 400 KB | Shown at 720px wide at the top of the README |

## Wanted

| File | Shot |
|------|------|
| `hero.jpg` | The projects together on a desk or shelf |
| `night_light.jpg` | The Night Light glowing amber at bedtime |
| `led_grid.gif` | The LED Grid playing Tetris by itself |
| `led_panel.jpg` | The LED Panel showing the time on a desk |
| `led_tie.jpg` | The LED Tie being worn, scrolling a phrase |
| `ai_camera.jpg` | The AI Camera beside its web UI showing a classified image |
| `carbon_intensity.jpg` | The Carbon Intensity strip glowing green |
| `spark.jpg` | Spark on a desk, lit (once its PR lands) |

`wobble.png` is done: eight faces from the [printable guide](../../wobble/wobble-guide.pdf), which `wobble/tools/shots.py` captured off the screen.
