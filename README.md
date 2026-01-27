# powerctl-menu

powerctl-menu is a small GTK3 popup application written in C that provides a keyboard-driven power menu (Logout, Shutdown, Restart, Cancel).
It’s designed to be fast, lightweight, and friendly to tiling / Wayland compositors like Hyprland.

The UI is fully keyboard-navigable and themeable via an external CSS file.

## Features
 * ⌨️ Keyboard navigation
 * ↑ / ↓ to move between buttons
 * 🎨 User-configurable CSS theming
 * 🧠 Command execution based on config options

## Configuration
Upon first execution the folder `powerctl-menu` is created in `~/.config/`.
Inside is the file `powerctl.conf` and an empty folder `theme`.

This is the base configuration of file `powerctl.conf`:
```
# shutdown config
logout=hyprctl dispatch exit
restart=systemctl reboot
shutdown=systemctl poweroff
# theme= # theme location
```
If not clear enough, here a quick explanation of the configuration:
+ `logout`: which command to execute when selecting this option
  + hyprlands exit method by default
+ `restart`: which command to execute when selecting this option 
+ `shutdown`: which command to execute when selecting this option
+ `theme`: which css file to load for styling
  + must be an absolute path 

## Styling
If `theme` is not set, the popup will use your current gtk theme.

Here is a file called `dark-frosted-glas.css`.
```
* {
    background-color: transparent;
    color: #e0e0e0;
}

button {
    background: transparent;
    border: none;
    box-shadow: none;
    outline: none;
}

window {
    background-color: rgba(0, 0, 0, 0.6);
    border-radius: 16px;
    padding: 16px;
}

button:focus  {
    background: transparent;
    border: none;
    box-shadow: none;
    outline: none;
    background-color: rgba(255,255,255,0.08);
}
```
This file and more can be found in the `/theme` subfolder in this repository.

### Screenshot
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/b10b95a2-4211-4b37-b616-097c47793a42" />
<img width="2160" height="1440" alt="screenshot_2026-01-27_17-52-17" src="https://github.com/user-attachments/assets/a71d5b1e-d871-43ab-99a1-9baa8e6283d1" />


