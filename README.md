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

If `theme` is not set, the popup will use your current gtk theme.
