# VSR (Delorean Time Machine)

This [repository](https://vsr.out-a-ti.me) holds the most current firmware for a replica of the Voltage Systems Regulator ("VSR") known from the Delorean Time Machine, fully compatible with the [CircuitSetup](https://circuitsetup.us) line of props. A kit might perhaps be at some point available [here](https://movieprops.blog/shop/); you can, however, make your own circuit boards using the files in the [Electronics](https://github.com/realA10001986/VSR/tree/master/Electronics) folder.

[<img src="img/myvsr1s.jpg">](img/myvsr1b.jpg)
[<img src="img/myvsr3s.jpg">](img/myvsr3b.jpg)
[<img src="img/myvsr2.jpg">](img/myvsr2b.jpg)

| [![Watch the video](https://img.youtube.com/vi/1LagpGr1U88/0.jpg)](https://youtu.be/1LagpGr1U88) |
|:--:|
| Click to watch the video |

Features include

- various display modes, selectable by buttons: Pushwheel values, temperature (from directly connected sensor or from [CircuitSetup](https://circuitsetup.us) [Time Circuits Display](https://tcd.out-a-ti.me)) or speed (from a [Time Circuits Display](https://tcd.out-a-ti.me))
- [Time Travel](#time-travel) sequence, triggered by button, [Time Circuits Display](https://tcd.out-a-ti.me) or via [Home Assistant](#home-assistant--mqtt)
- [Music player](#the-music-player): Play mp3 files located on an SD card, controlled by buttons, [Time Circuits Display](https://tcd.out-a-ti.me) or HomeAssistant
- advanced network-accessible [Web Portal](#the-web-portal) for <!--remote control and-->setup (http://vsr.local)
- [wireless communication](#bttf-network-bttfn) with [Time Circuits Display](https://tcd.out-a-ti.me); used for synchronized time travels, alarm, night mode, fake power, temperature display and remote control through keypad
- [Home Assistant](#home-assistant--mqtt) (MQTT) support
- built-in OTA installer for firmware updates and audio files

For information on updating the firmware of your VSR, see [here](#firmware-installation--firmware-update).

<!--
#### What's new in version 2.01?
- A new feature of the Web Portal named "[Dash Board](#the-dash-board)" for remote controlling the VSR is introduced.
- Support for TCD "Dialogs" was added.
- The startup animation is now optional.
- More robost WiFi connect process when all props are powered on at the same time and in case of DHCP timeouts.
- Future firmware updates can be done through SD card, without WiFi.
-->

#### What's new in 2.00

- Re-arrange WiFi Configuration page for a better user experience
- BTTFN: "Hostname of TCD" now defaults to "timecircuits" instead of being empty. As a result, a factory-fresh VSR now connects to a TCD in the network without any user configuration changes.
- Deleting static IP data or temporarily clearing the VSR-AP password now requires holding button ```10``` during (real) power-on and, while still holding ```10```, pressing ```9``` exactly twice. The old procedure (holding 4C in Admin button mode) no longer applies.
- Holding button ```10``` during (real)power-on and, while still holding ```10```, pressing ```4C``` exactly five times within 10 seconds resets all settings to factory defaults.
- New sound-pack (VR05)
- Sound-pack uploads are done through the top file selector, and no longer through the bottom one. The bottom one is for custom mp3 file upload only.
- **Future firmware updates may only consist of one single file instead of "main firmware" plus "sound-pack". Firmware updates will require an SD card. In order to update to versions beyond 2.00, version 2.00 must be installed first.**

## Initial Configuration

**Some key features of your VSR require an SD card.** The first step is therefore to put a **good-quality** ("endurance", "industrial", "long life", ...) **microSD card into the card slot**. The SD card can, of course, carry your custom [sound](#sound-substitution) and [music](#the-music-player) files, but should otherwise be empty, and must be inserted before powering up the VSR. It is not recognized if inserted while the VSR is running. Furthermore, do not remove the SD card while the VSR is powered.

>SD/SDHC/SDXC cards up to 32GB are supported. The card needs to be FAT32-formatted (not exFAT). Transcend, Sandisk Industrial and Ultra, Verbatim Premium and Samsung Pro Endurance SDHC cards usually work fine. Some SD cards might not be recognized due to off-specs initialization quirks. SDUC cards are not supported.

The second step is to establish access to the VSR's configuration website ("Web Portal") in order to configure your VSR:

- Power up the VSR and wait a few seconds.
- Connect your computer or handheld device to the WiFi network "VSR-AP".
- Navigate your browser to http://vsr.local or http://192.168.4.1 to enter the Web Portal.

### Connecting to a WiFi network

Your VSR knows two ways of WiFi operation: Either it creates its own WiFi network or it connects to a pre-existing WiFi network.

As long as the VSR is unconfigured, it creates its own WiFi network named "VSR-AP". This mode of operation is called "**Access point mode**", or **"AP-mode"**. In this mode, computers/handhelds can connect to your VSR in order to access the Web Portal, but ways of communication end right here. There is no inter-prop-communication ([BTTFN](#bttf-network-bttfn)) and no [HA/MQTT](#home-assistant--mqtt).

![APmode](img/apmode.png)

It is ok to leave it in AP-mode, predominantly if used stand-alone. To keep operating your VSR in AP-mode, simply _do not configure_ a WiFi network connection as described below.

<details>
<summary>More...</summary>

>Please do not leave computers/handhelds permanently connected to the VSR in AP-mode. These devices might think they are connected to the internet and therefore hammer your VSR with DNS and HTTP requests which might lead to disruptions.

>If you wish for your device to remain in AP-mode, please select a suitable WiFi channel on the Web Portal's "WiFi Configuration" page. See [here](#-wifi-channel).

> In AP-mode, the VSR can switch off WiFi to save power. See [here](#wifi-power-saving-features).

</details>

#### Home setup with a pre-existing local WiFi network

In this case, you can connect your VSR to your home WiFi network. This allows for inter-prop-communication ([BTTFN](#bttf-network-bttfn)) and [HA/MQTT](#home-assistant--mqtt).

![STAmode-home](img/stamode-home.png)

Click on "WiFi Configuration" and either select a network from the top of the page or enter a WiFi network name (SSID), and enter your WiFi password. After saving the WiFi network settings, your VSR reboots and tries to connect to your selected WiFi network.

<details>
<summary>More...</summary>

>If there are several APs with identical SSID nearby, you can select a specific AP by its BSSID (AP's MAC address). You can either manually find out your AP's BSSID and enter it or have it filled out automatically: Click "Scan for networks", then "Show all APs". If you click on an AP, its BSSID will be copied into BSSID field in the form below. To see which AP is which, hover over the name to see its BSSID as a tooltip.

>Your VSR requests an IP address via DHCP, unless you entered valid data in the fields for static IP addresses (IP, gateway, netmask, DNS). If the device is inaccessible as a result of incorrect static IPs,
>- power-down the device,
>- press button ```10``` and keep it pressed,
>- power-up the device,
>- wait until the display shows an animation,
>- press button ```9``` twice within 10 seconds (the display will show "RST" after the second press),
>- then release button ```10```.
>
>This procedure causes static IP data to be deleted; the device will return to using DHCP.
</details>

If the VSR fails to connect, it falls back to AP-mode. You can trigger another connection attempt by _holding_ button ```10``` in [Admin button mode](#admin-mode).

#### Places without a WiFi network

In this case and with no [Time Circuits Display](https://circuitsetup.us/product/complete-time-circuits-display-kit/) at hand, keep your VSR operating in AP-mode.

If you have a TCD, you can connect your VSR to the TCD's own WiFi network. 

![STAmode-car](img/stamode-car.png)

This setup is meant for cars, but suitable for any place with no WiFi network. See [here](#car-setup) for details.

After completing WiFi setup, your VSR is ready for use; you can also continue configuring it to your personal preferences through the Web Portal.

## The Web Portal

The "Web Portal" is the VSR's configuration web site. <!-- It features a Dash Board for remote control and provides pages to configure your VSR. -->

| ![The Web Portal](img/cpm.png) |
|:--:| 
| *The Web Portal's main page* |

It can be accessed as follows:

#### If VSR is in AP mode

- Connect your computer or handheld device to the WiFi network "VSR-AP".
- Navigate your browser to http://vsr.local or http://192.168.4.1 to enter the Web Portal.
- (For proper operation, please disconnect your computer or handheld from VSR-AP when you are done with configuring your VSR. These devices can cause high network traffic, resulting in severe performance penalties.)

#### If VSR is connected to a WiFi network

- Connect your handheld/computer to the same (WiFi) network to which your VSR is connected, and
- navigate your browser to http://vsr.local  <details><summary>More...</summary>

  >Accessing the Web Portal through this address requires the operating system of your handheld/computer to support Bonjour/mDNS: Windows 10 version TH2     (1511) [other sources say 1703] and later, Android 13 and later; MacOS and iOS since the dawn of time.

  >If connecting to http://vsr.local fails due to a name resolution error, you need to find out your VSR's IP address: _Hold_ all three buttons until "ADM" is displayed, release all buttons and afterwards press button ```4C```. Your VSR will display its current IP address (a. - b. - c. - d). Then, on your handheld or computer, navigate to http://a.b.c.d (a.b.c.d being the IP address as displayed on your VSR) in order to enter the Web Portal.</details>

In the main menu, click on "Settings" to configure your VSR. 

| [<img src="img/cps-frag.png">](img/cp_setup.png) |
|:--:| 
| *Click for full screenshot* |

A full reference of the Web Portal is [here](#appendix-a-the-web-portal).

## Basic Operation

By default, the display shows the value selected by the pushwheels, with slight fluctuations (which can be disabled in the Web Portal). Changing the pushwheels results in the display adapting to the new value, which is done smoothly (which also can be disabled in the Web Portal).

>Buttons can be _pressed_, which means a brief press-and-release, or _held_, meaning pressing and holding the button for 2 seconds.

### Display modes

The three-digit display can be used for the pushwheel number, temperature or speed.

To display temperature, a temperature sensor needs to be connected to either your VSR or your Time Circuits Display (TCD), and in the latter case your VSR needs to be connected to the TCD via BTTFN.

To display speed, a TCD with either a GPS receiver or a rotary encoder for speed is required, and your VSR needs to be connected to the TCD via BTTFN.

Display modes are chosen by selecting the _Operation_ button mode, and then _holding_ a single button until two beeps are emitted from your VSR, as described below. If an SD card is present, the selected display mode is saved 10 seconds after its activation.

### Button modes

>Buttons can be _pressed_, which means a brief press-and-release, or _held_, meaning pressing and holding the button for 2 seconds.

There are four button modes: Light ("LGT"), Operation ("OPR"), Music Player ("MUS") and Admin ("ADM"). To select a button mode, two or three buttons must be _held_ simultaneously until the display shows the selected mode. If an SD card is present, the selected button mode is saved 10 seconds after its activation.

<table>
    <tr>
    <td align="center"><img src="img/bmode0.png"></td><td><a href="#light-mode">Light mode</a></td>
    </tr>
    <tr>
    <td align="center"><img src="img/bmode1.png"></td><td><a href="#operation-mode">Operation mode</a></td>
    </tr>
    <tr>  
    <td align="center"><img src="img/bmode2.png"></td><td><a href="#music-player-mode">MusicPlayer mode</a></td>
    </tr>
    <tr>
    <td align="center"><img src="img/bmode3.png"></td><td><a href="#admin-mode">Admin mode</a></td>
    </tr>
</table>

#### Light mode 

In this mode, the buttons light up when briefly pressed, and stay lit after _holding_ a button. At the next press, the light will go off again. This mode is only for playing with the lights, the buttons have no other function.

#### Operation mode

  <table>
    <tr><td></td><td>Brief press</td><td>Hold</td></tr>
    <tr>
     <td align="center"><img src="img/b9.png"></td><td>Trigger time travel</td>
     <td><a href="#display-modes">Display mode</a>: Pushwheel number</td>
    <tr>
     <td align="center"><img src="img/b10.png"></td><td>Play "<a href="#additional-custom-sounds">key3.mp3</a>" on SD</td>
      <td><a href="#display-modes">Display mode</a>: <a href="#temperature-display">Temperature</a></td>
    </tr>
    <tr>
     <td align="center"><img src="img/b4c.png"></td><td>Play "<a href="#additional-custom-sounds">key6.mp3</a>" on SD</td>
      <td><a href="#display-modes">Display mode</a>: <a href="#speed-display">Speed</a></td>
    </tr>
</table>

#### Music Player mode

  <table>
     <tr><td></td><td>Brief press</td><td>Hold</td></tr>
    <tr>
     <td align="center"><img src="img/b9.png"></td><td>Previous track</td>
      <td>Go to track #0</td>
    </tr>
    <tr>
     <td align="center"><img src="img/b10.png"></td><td>Play/Stop</td>
      <td>Enable shuffle mode</td>
    </tr>
    <tr>
     <td align="center"><img src="img/b4c.png"></td><td>Next track</td>
      <td>Disable shuffle mode</td>
    </tr>
</table>

#### Admin mode

  <table>
    <tr><td></td><td>Brief press</td><td>Hold</td></tr>
    <tr>
     <td align="center"><img src="img/b9.png"></td><td>Volume up</td><td>Toggle <a href='#car-setup'>Car mode</a></td>
    </tr>
    <tr>
     <td align="center"><img src="img/b10.png"></td><td>Volume down</td><td><a href="#wifi-power-saving-features">Re-enable WiFi</a> or re-try to <a href="#home-setup-with-a-pre-existing-local-wifi-network">connect to WiFi</a></td>
    </tr>
    <tr>
     <td align="center"><img src="img/b4c.png"></td><td>Display IP address</td><td>-</td>
    </tr>
</table>

[Here](https://github.com/realA10001986/VSR/blob/CheatSheet.pdf) is a cheat sheet for printing or screen-use.

## Time Travel

To trigger a "time travel" stand-alone, select the _Operation_ [button mode](#button-modes), and press button ```9```.

You can also connect a dedicated time travel button to your VSR; the button must connect "TT" to "3.3V" on the 4-pin connector on the Control Board. Pressing this button briefly will trigger a time travel.

Other ways of triggering a time travel are available if a [Time Circuits Display](#connecting-a-time-circuits-display) is connected.

#### Time Travel output

During a time travel sequence, the 4pin connector's "IO14" pin is HIGH (2.7-3.3V), otherwise LOW. This can be used for flux lights to light up during a time travel, for instance. 

Please do not power any peripheral through this pin; instead, use a Standard 3.3V relay module ("1 channel 3.3V relay module"), and connect 
- "GND" of the Control Board's connector to "-"/"GND"/"DC-" on the relay module,
- "IO14" of the connector to "S"/"IN" on the relay module, and
- "3.3V" of the connector to "+"/"VCC"/"3.3V"/"DC+" on the relay module.

## Temperature Display

As mentioned above, your VSR can display temperature. The temperature value can come from either a connected temperature sensor or from the TCD - if the latter has a sensor connected and is connected to your VSR via [BTTFN](#bttf-network-bttfn).

The following sensor types are supported for direct (i2c) connection to your VSR: 
- [MCP9808](https://www.adafruit.com/product/1782) (address 0x18 - non-default),
- [BMx280](https://www.adafruit.com/product/2652) (0x77),
- [SI7021](https://www.adafruit.com/product/3251),
- [SHT40](https://www.adafruit.com/product/4885) (0x44),
- [SHT45](https://www.adafruit.com/product/5665) (0x44),
- [TMP117](https://www.adafruit.com/product/4821) (0x49),
- [AHT20/AM2315C](https://www.adafruit.com/product/4566),
- [HTU31D](https://www.adafruit.com/product/4832) (0x41 - non-default),
- [MS8607](https://www.adafruit.com/product/4716),
- [HDC302x](https://www.adafruit.com/product/5989) (0x45 - non-default)

All of those are readily available on breakout boards from Adafruit or Seeed (Grove); the links in above list lead to tested example products.

The sensor needs to be wired as follows:

<table>
    <tr>
     <td align="center">Sensor PCB</td><td align="center">VSR control board</td>
    </tr>    
    <tr>
     <td align="center">GND or "-"</td>
     <td align="center">GND</td>
    </tr>
    <tr>
     <td align="center">VIN or 5V or "+"</a></td>
     <td align="center">5V</td>
    </tr>
    <tr>
     <td align="center">SDA<br>(SDI on BME280)</td>
     <td align="center">SDA</td>
    </tr>
    <tr>
     <td align="center">SCL<br>(SCK on BME280)</td>
     <td align="center">SCL</td>
    </tr>
</table>

For longer cables, ie >50cm (>20in), I recommend using a twisted pair cable, and to connect it as follows:

![i2clongcable](img/i2clongcable.png)

>Important: The VSR control board delivers and drives the i2c bus on 5V. Most sensors operate on 3.3V. Therefore, you cannot connect the chips directly to the VSR control board without a level-shifter. This goes for the power supply as well as the i2c bus signals (SDA, SCL). I only use readily available sensor breakout boards that include level-shifters.

## Speed Display

Your VSR can also display speed, provided a TCD is connected through [BTTFN](#bttf-network-bttfn), and the TCD has either a GPS receiver or a rotary encoder configured for speed, or a [Futaba Remote Control](https://remote.out-a-ti.me) is present. Please see [here](https://tcd.out-a-ti.me) for more information.

## Sound Customization

### Sound substitution

The VSR's built-in sound effects can be substituted by your own sound files stored on the SD card. These files will be played back directly from the SD card during operation, so the SD card has to remain in the slot.

Your replacements need to be put in the root (top-most) directory of the SD card, be in mp3 format (128kbps max) and named as follows:
- "startup.mp3". Played when the VSR is connected to power and has finished booting;
- "ttstart.mp3"/"ttend.mp3". Played at the beginning/the end of a time travel sequence. (The "humm" sound cannot be substituted.)
- "alarm.mp3". Played when the alarm sounds (triggered by a Time Circuits Display via BTTFN or MQTT);
- "button.mp3", "buttonl.mp3", "button_bad.mp3": Button click sounds.

### Additional Custom Sounds

The firmware supports some additional user-provided sound effects, which it will load from the SD card. If the respective file is present, it will be used. If that file is absent, no sound will be played.

- "key1.mp3" - "key9.mp3": Will be played upon keypad commands ```850x``` (x=1-9) or ```800x``` (x being 1, 3, 4, 6, 7 or 9) on the TCD (connected through BTTFN). Additionally, "key3.mp3"/"key6.mp3" will be played when you press ```10```/```4C``` in _Operation_ [button mode](#button-modes)

> The seemingly odd numbering of the 800x range is because of synchronicity with other props, especially the TCD and its keymap where the Music Player occupies keys 2, 5, 8. Likewise, ```8002```, ```8005``` and ```8008``` control the VSR's Music Player (prev, play/stop, next).

Those files are not provided here. You can use any mp3, with a bitrate of 128kpbs or less.

### Installing Custom & Replacement Audio Files

Replacements and custom sounds can either be uploaded through the Web Portal or copied to the SD card’s root folder using a computer.

Uploading through the Web Portal works like this: On the main menu, click "Update & Upload". Afterwards choose one or more mp3 files to upload using the _bottom_ file selector, and click "UPLOAD". The firmware will store the uploaded mp3 files on the SD card.

To delete a file from the SD card, upload a file whose name is prefixed with "delete-". For example: To delete "key3.mp3" from the SD card, upload a file named "delete-key3.mp3"; the file's contents does not matter, so it's easiest to use a newly created empty file. The firmware detects the "delete-" part and, instead of storing the uploaded file, it throws it away and deletes "key3.mp3" from the SD card.

For technical reasons, the VSR must reboot after mp3 files are uploaded in this way.

The maximum bitrate for mp3 files is 128kbps. 

The uploaded files are stored to the root folder of the SD card, so this way of uploading cannot be used to upload music files for the Music Player. 

## The Music Player

The firmware contains a simple music player to play mp3 files located on the SD card. 

> [!NOTE]
> The maximum mp3 bitrate is __128kpbs__. The free [Adapter&#10548;](https://macroplant.com/adapter/audio-converter) tool can re-encode your mp3 files in batches.

To be recognized, your mp3 files need to be organized in music folders named *music0* through *music9*. The folder number is 0 by default, i.e. the player starts searching for music in folder *music0*. The folder number can be changed in the Web Portal or through the TCD keypad (```805x```) or HA/MQTT (```MP_FOLDER_x```).

The names of the audio files must only consist of three-digit numbers, starting at 000.mp3, in consecutive order. No numbers should be left out. Each folder can hold up to 1000 files (000.mp3-999.mp3). 

Since manually renaming mp3 files is somewhat cumbersome, the firmware can do this for you: Just copy your files with their original filenames to a music folder of your choice; when selecting that folder, the files will be sorted alphabetically and renamed according to the 3-digit name scheme. (If you want your tracks in a specific order, you must rename them, for instance by inserting a letter or number at the start.) The renaming process can take a while (11 minutes for 1000 files in bad cases). Mac users are advised to delete the ._ files from the SD before putting it back into the VSR as this speeds up the process. hile the renaming is in progress, the VSR's display shows how many files are still left to be processed.

To add files to a music folder later, just copy them to the folder and delete the corresponding cache file "musicXc" (X being the folder number) located in the top-most folder. That way that the firmware knows that something has changed and will re-examine the folder. 

To start and stop music playback, press button ```10``` while in _MusicPlayer_ [button mode](#button-modes). Pressing ```9``` jumps to the previous track, pressing ```4C``` to the next one. (The same can be achieved by entering codes on the TCD's keypad: ```8002``` = previous track, ```8005``` = play/stop, ```8008``` = next track).

By default, the tracks are played in order, starting at 000.mp3, followed by 001.mp3 and so on. _Holding_ button ```10``` enables Shuffle mode, button ```4C``` disables Shuffle mode. The selected shuffle mode is saved and persistent. _Holding_ ```9``` restarts the player at track number 0.

See [here](#music-player-mode) and [here](#tcd-remote-command-reference) for a list of controls of the music player.

While the music player is playing music, other sound effects are disabled/muted. Initiating a time travel stops the music player. The TCD-triggered alarm will, if so configured, sound and stop the music player.

<!--
## The Dash Board

The Dash Board is a page on the Web Portal that allows controlling many of the VSRs features, such as triggering a Time Travel, selecting the display mode, controlling the music player, and more. 

...Pic...

Remarks:
- A red "X" after clicking a button means a feature is unavailable at the time or the action failed.
- If you see a padlock and a "reload" symbol, the Dash Board is locked and you need to reload the page in order to unlock it. 
-->

## Connecting a Time Circuits Display

### BTTF-Network ("BTTFN")

The TCD can communicate with the VSR wirelessly, via the built-in "**B**asic-**T**elematics-**T**ransmission-**F**ramework" over WiFi. It can send out information about a time travel and an alarm, and the VSR queries the TCD for speed, temperature and some other data. Furthermore, the TCD's keypad can be used to remote-control the VSR.

| [![Watch the video](https://img.youtube.com/vi/u9oTVXUIOXA/0.jpg)](https://youtu.be/u9oTVXUIOXA) |
|:--:|
| Click to watch the video |

BTTFN requires the props all to be connected to the same network, such as, for example, your home WiFi network, or the TCD acting as access point. BTTFN does not work over the Internet.

![STAmode-home](img/stamode-home.png)

<p>&nbsp;</p>

![STAmode-car](img/stamode-car.png)

<details>
<summary>More...</summary>

>The term "WiFi network" is used for both "WiFi network" and "ip subnet" here for simplicity reasons. However, for BTTFN communication, the devices must be on the same IP subnet, regardless of how they take part in it: They can be connected to different WiFi networks, if those WiFi networks are part of the same ip subnet.

</details>

To connect your VSR to the TCD, just enter the TCD's hostname - usually "timecircuits" - in the **_Hostname of TCD_** field in the VSR's Web Portal. On the TCD, no special configuration is required. 
  
Afterwards, the VSR and the TCD can communicate wirelessly and 
- play time travel sequences in sync,
- both play an alarm-sequence when the TCD's alarm occurs,
- the VSR can be remote controlled through the TCD's keypad (command codes ```8xxx```),
- the VSR queries the TCD for temperature and speed for display,
- the VSR queries the TCD for fake power and night mode, in order to react accordingly if so configured,
- the VSR's Time Travel button can trigger a synchronized Time Travel on all BTTFN-connected devices, just like if that Time Travel was triggered through the TCD.

### TCD remote command reference

<table>
   <tr><td align="center">Function</td><td align="center">Code on TCD</td></tr>
    <tr>
     <td align="left">Select pushwheel display mode</td>
     <td align="left"><code>8010</code></td>
    </tr>
    <tr>
     <td align="left">Select <a href="#temperature-display">temperature</a> display mode</td>
     <td align="left"><code>8011</code></td>
    </tr>
    <tr>
     <td align="left">Select <a href="#speed-display">speed</a> display mode</td>
     <td align="left"><code>8012</code></td>
    </tr>
    <tr>
     <td align="left">Set volume level (00-20)</td>
     <td align="left"><code>8300</code> - <code>8320</code></td>
    </tr>
    <tr>
     <td align="left">Set brightness level (00-15)</td>
     <td align="left"<td><code>8400</code> - <code>8415</code></td>
    </tr>
    <tr>
     <td align="left"><a href="#the-music-player">Music Player</a>: Play/Stop</td>
     <td align="left"><code>8005</code></td>
    </tr>
    <tr>
     <td align="left"><a href="#the-music-player">Music Player</a>: Previous track</td>
     <td align="left"><code>8002</code></td>
    </tr>
    <tr>
     <td align="left"><a href="#the-music-player">Music Player</a>: Next track</td>
     <td align="left"><code>8008</code></td>
    </tr>
    <tr>
     <td align="left"><a href="#the-music-player">Music Player</a>: Select music folder (0-9)</td>
     <td align="left"><code>8050</code> - <code>8059</code></td>
    </tr>
    <tr>
     <td align="left"><a href="#the-music-player">Music Player</a>: Shuffle off</td>
     <td align="left"><code>8222</code></td>
    </tr>
    <tr>
     <td align="left"><a href="#the-music-player">Music Player</a>: Shuffle on</td>
     <td align="left"><code>8555</code></td>
    </tr> 
    <tr>
     <td align="left"><a href="#the-music-player">Music Player</a>: Go to track 0</td>
     <td align="left"><code>8888</code></td>
    </tr>
    <tr>
     <td align="left"><a href="#the-music-player">Music Player</a>: Go to track xxx</td>
     <td align="left"><code>8888xxx</code></td>
    </tr>
    <tr>
     <td align="left">Play "<a href="#additional-custom-sounds">key1.mp3</a>"</td>
     <td align="left"><code>8501</code> / <code>8001</code></td>
    </tr>
   <tr>
     <td align="left">Play "<a href="#additional-custom-sounds">key2.mp3</a>"</td>
     <td align="left"><code>8502</code></td>
    </tr>
    <tr>
     <td align="left">Play "<a href="#additional-custom-sounds">key3.mp3</a>"</td>
     <td align="left"><code>8503</code> / <code>8003</code></td>
    </tr>
    <tr>
     <td align="left">Play "<a href="#additional-custom-sounds">key4.mp3</a>"</td>
     <td align="left"><code>8504</code> / <code>8004</code></td>
    </tr>
    <tr>
     <td align="left">Play "<a href="#additional-custom-sounds">key5.mp3</a>"</td>
     <td align="left"><code>8505</code></td>
    </tr>
    <tr>
     <td align="left">Play "<a href="#additional-custom-sounds">key6.mp3</a>"</td>
     <td align="left"><code>8506</code> / <code>8006</code></td>
    </tr>
    <tr>
     <td align="left">Play "<a href="#additional-custom-sounds">key7.mp3</a>"</td>
     <td align="left"><code>8507</code> / <code>8007</code></td>
    </tr>
    <tr>
     <td align="left">Play "<a href="#additional-custom-sounds">key8.mp3</a>"</td>
     <td align="left"><code>8508</code></td>
    </tr>
    <tr>
     <td align="left">Play "<a href="#additional-custom-sounds">key9.mp3</a>"</td>
     <td align="left"><code>8509</code> / <code>8009</code></td>
    </tr>
    <tr>
     <td align="left">Display current IP address</td>
     <td align="left"><code>8090</code></td>
    </tr>
     <tr>
     <td align="left">Disable <a href="#car-setup">Car mode</a><sup>1</sup></td>
     <td align="left"><code>8990</code></td>
    </tr>
    <tr>
     <td align="left">Enable <a href="#car-setup">Car mode</a><sup>1</sup></td>
     <td align="left"><code>8991</code></td>
    </tr>
    <tr>
     <td align="left">Reboot the device<sup>1</sup></td>
     <td align="left"><code>8064738</code></td>
    </tr>
</table>

1: Not supported through HA/MQTT [_INJECT_](#the-inject_x-command) command

[Here](CheatSheet.pdf) is a cheat sheet for printing or screen-use.

### Connecting a TCD by wire

>A wired connection only allows for synchronized time travel sequences, no other communication takes place. A wireless connection over BTTFN/WiFi is much more powerful and therefore recommended over a wired connection.

For a connection by wire, connect GND and GPIO on the VSR's "Time Travel" connector to the TCD like in the table below:

<table>
    <tr>
     <td align="center">VSR</td>
     <td align="center">TCD with control board >=1.3</td>
     <td align="center">TCD with control board 1.2</td>
    </tr>
   <tr>
     <td align="center">GND of "Time Travel" connector</td>
     <td align="center">GND of "Time Travel" connector</td>
     <td align="center">GND of "IO14" connector</td>
    </tr>
    <tr>
     <td align="center">TT of "Time Travel" connector</td>
     <td align="center">TT OUT of "Time Travel" connector</td>
     <td align="center">IO14 of "IO14" connector</td>
    </tr>
</table>

_Do not connect 3V3 to the TCD!_

Next, head to the Web Portal and set the option **_TCD connected by wire_**. On the TCD, the option [TT-OUT] _"signals Time Travel"_ must be checked.

<details>
<summary>More...</summary>
   
>You can connect both the TCD and a button to the TT connector. However, the button should not be pressed when the option **_TCD connected by wire_** is set, as it might yield unwanted results. Also, note that the button connects to IO13 and 3_3V (not GND!).

</details>

## Home Assistant / MQTT

By means of MQTT, the VSR can be remote controlled through commands sent to **bttf/vsr/cmd**.

The VSR supports MQTT protocol versions 3.1.1 and 5.0.

### Control the VSR via MQTT

The VSR can be controlled through messages sent to topic **bttf/vsr/cmd**. Supported commands are
- ```TIMETRAVEL```: Start a [time travel](#time-travel)
- ```DISPLAY_PW```: Set [display mode](#display-modes) to "pushwheels"
- ```DISPLAY_TEMP```: Set [display mode](#display-modes) to "temperature"
- ```DISPLAY_SPEED```: Set [display mode](#display-modes) to "speed"
- ```MP_PLAY```: Starts the [Music Player](#the-music-player)
- ```MP_STOP```: Stops the [Music Player](#the-music-player)
- ```MP_NEXT```: Jump to next track
- ```MP_PREV```: Jump to previous track
- ```MP_SHUFFLE_ON```: Enables shuffle mode in [Music Player](#the-music-player)
- ```MP_SHUFFLE_OFF```: Disables shuffle mode in [Music Player](#the-music-player)
- ```MP_FOLDER_x```: x being 0-9, set folder number for [Music Player](#the-music-player)
- ```MP_REQSTATUS```: Publish current [music player status](#-publish-music-player-status-to-bttfvsrmpstatus) to bttf/vsr/mpstatus
- ```VOLUME_UP```, ```VOLUME_DOWN```: Increase/decrease volume by a notch
- ```VOLUME_SET_x```: Set volume to x% (x=0-100)
- ```PLAYKEY_x```: Play keyX.mp3 (from SD card), X being in the range from 1 to 9.
- ```STOPKEY```: Stop playback of keyX file. Does nothing if no keyX file is currently played back.
- ```INJECT_x```: See immediately below.

#### The INJECT_x command

This command allows remote control of the VSR through HA/MQTT in the same way as through the TCD keypad by injecting commands into the VSR command queue (hence the name). Commands are listed [here](#tcd-remote-command-reference); nearly all are supported. For example:

To set volume level to 10 (```8310```), issue the following command: ```INJECT_8310```

To play "key2.mp3" (```8502```), issue ```INJECT_8502```

To select the 'music1' folder (```8051```), issue ```INJECT_8051```

### Setup

MQTT requires a "broker" such as [mosquitto](https://mosquitto.org/), [Cassandana](https://github.com/mtsoleimani/cassandana), [RabbitMQ](https://www.rabbitmq.com/), [Ejjaberd](https://www.ejabberd.im/), [HiveMQ](https://www.hivemq.com/) or [EMQX](https://www.emqx.com/), to name a few. For proper operation with low latency, running the broker on your local network is recommended.

![STAmode-mqtt](img/stamode-mqtt.png)

The broker's address needs to be configured in the Web Portal. It can be specified by either domain or IP (IP preferred). The default port is 1883. If a different port is to be used, append a ":" followed by the port number to the domain/IP, such as "192.168.1.5:1884".  

If your broker supports protocol version 3.1.1, stick with 3.1.1. Version 5.0 has no advantages, but more overhead.

If your broker does not allow anonymous logins, a username and password can be specified.

Limitations: TLS/SSL not supported; ".local" domains (MDNS, Bonjour) not supported; the machine running the broker must respond to PING (ICMP) echo requests. MQTT is disabled when your VSR is operated in AP-mode or when connected to the TCD run in AP-Mode (TCD-AP).

## Car Setup

If your VSR, along with a [Time Circuits Display](https://tcd.out-a-ti.me/), is mounted in a car or other places without a local WiFi network, the following network configuration is recommended:

![STAmode-car](img/stamode-car2.png)

This configuration can easily be achieved by putting both the TCD and the VSR in *Car Mode*:

#### TCD

- Set **_Power save timer_** to 0 (zero) in the "AP-mode settings" section on the *WiFi Configuration* page
- Put your TCD in [*Car Mode*](https://tcd.out-a-ti.me/#car-mode) by issuing keypad command ```991```.

#### VSR

One-time configuration steps:
- Enter the Web Portal on the VSR, click on *Settings* and check that the hostname of the TCD (usually "timecircuits") is present in the  **_Hostname of TCD_** under *Wireless communication (BTTF-Network)* settings.
- Furthermore, on the *WiFi Configuration* page, check that the TCD's WiFi network name (SSID; usually "TCD-AP") and password (if the TCD is configured with a password) are present under *Car mode settings*.

If everything is in place, you can enable Car mode on the VSR by holding button ```9``` in Admin button mode for 2 seconds. The VSR will reboot and attempt to connect to the TCD's AP.

You can switch between your "normal" (home, iPhone, ..) WiFi connection and Car mode by holding button ```9``` in Admin button mode.

To access the VSR's Web Portal in Car mode, connect your handheld or computer to the TCD's WiFi network ("TCD-AP"), and direct your browser to http://vsr.local.

  ><details><summary>If that fails...</summary>
  >If connecting to http://vsr.local fails due to a name resolution error, briefly press ```4C``` in Admin button mode, or go to the TCD's keypad menu, navigate to "BTTFN CLIENTS", and look for the VSR's IP address there; then direct your browser to the IP by using the URL http://a.b.c.d (a-d being the IP address displayed on the VSR's or the TCD' display).</details>

## WiFi Power Saving Features

The Web Portal offers an option for WiFi power saving for AP-mode (ie when the device acts as an access point). This option configures a timer after whose expiration WiFi is switched off; the device is no longer transmitting or receiving data over WiFi.

The timer can be set to 0 (which disables it; WiFi is never switched off; this is the default) or 10-99 minutes. 

After WiFi has been switched off due to timer expiration, it can be re-enabled by holding button ```10``` in [Admin button mode](#admin-mode), in which case the timers are restarted (ie WiFi is again switched off after timer expiration).

> Holding ```10``` in Admin button mode also triggers a re-connection attempt in case your configured WiFi network was not available when the VSR was trying to connect, see [here](#home-setup-with-a-pre-existing-local-wifi-network).

## Firmware Installation / Firmware Update

<!--The firmware update process consists of uploading a file through the Web Portal. The following instructions apply if your VSR is running 2.00. If your current firmware version is below 2.00, please see [here]() on update instructions.

First, download the firmware file. It is contained in every [Release package](https://github.com/realA10001986/VSR/releases/latest) as an "Asset" and named "**vsr-Vx.xxx-XXXX.bin**".

> [!TIP]
> If you want to update several props at a time, you can download all current firmwares from one place: https://all.out-a-ti.me

To update the firmware of your VSR
- enter the [Web Portal](#the-web-portal),
- click on "Update & Upload",
- select the downloaded firmware file in the _top_ file selector, and
- click on *Update*.
-->
The firmware consists of two parts: The main firmware, and a sound-pack.

First, download main firmware and sound-pack. Both files are in every [Release package](https://github.com/realA10001986/VSR/releases/latest), and named
- "**vsr-A10001986-Vx.xx.bin**", and
- "**VSRA-VRxx.bin**".

> [!TIP]
> &#127381; If you want to update several props at a time, you can download all current firmwares from one place: https://all.out-a-ti.me

### Main firmware

To update the main firmware of your VSR, 
- enter the [Web Portal](#the-web-portal),
- click on "Update & Upload",
- select the downloaded main firmware file in the _top_ file selector, and
- click on *Update*. 

<details>
<summary>Installing on a fresh ESP32...</summary>
If you are using a fresh ESP32, please go <a href="https://install.out-a-ti.me">here</a> and follow the instructions, or - if you are a nerd and want to deal with source code, compilers'n'stuff - see <a href="https://github.com/realA10001986/VSR/blob/master/vsr-A10001986/vsr-A10001986.ino">vsr-A10001986.ino</a> for detailed build and upload information.
</details>
  
### Sound-pack installation

After updating the main firmware, there will be a notification on the Web Portal (and the VSR will briefly display "INS"-"SND"-"PCK" at startup) when/if the sound-pack also needs to be updated. 

_Installing the sound-pack requires an [SD card](#initial-configuration)._

To update the sound-pack of your VSR, 
- enter the [Web Portal](#the-web-portal),
- click on "Update & Upload",
- select the VSRA-VRxx.bin file in the _top_ file selector, and
- click on *Update*.

<details>
<summary>Alternative way</summary>
<br>
Alternatively, you can install the sound-pack the following way:
<ul>
<li>Using a computer, copy "VSRA-VRxx.bin" to a FAT32 formatted SD card and rename it to "VSRA.bin",</li>
<li>power down the VSR,</li>
<li>insert this SD card into the slot and</li>
<li>power up the VSR; the sound-pack will be installed automatically.</li>
</ul>
</details>

## Factory Reset

To reset your VSR to factory default settings, 
- power-down the device,
- press button ```10``` and keep it pressed,
- power-up the device,
- wait until the display shows an animation,
- press button ```4C``` exactly five times within 10 seconds (the display will show "FAC" after the fifth press),
- then release button ```10```.

Since any configured WiFi connection is deleted as well, the VSR will reboot in AP-mode.

---

## Appendix A: The Web Portal

### Main page

##### &#9193; WiFi Configuration
<!--
##### &#9193; Dash Board

This enters the [Dash Board](#the-dash-board).
-->

This leads to the [WiFi configuration page](#wifi-configuration)

##### &#9193; Settings

This leads to the [Settings page](#settings).

##### &#9193; HA/MQTT Settings

This leads to the [HomeAssistant/MQTT Settings page](#hamqtt-settings).

##### &#9193; Update & Upload

This leads to the firmware update and audio upload page.

See [here](#firmware-installation--firmware-update) for firmware update instructions.

This page is also for uploading [custom or replacement sound files](#installing-custom--replacement-audio-files) to the SD card:
- Select one or more mp3 file(s) in the _bottom_ file selector (max 16 files at a time) and
- click *Upload*.

---

### WiFi Configuration

Through this page you can either connect your VSR to your local WiFi network or configure AP mode. 

#### <ins>Connecting to an existing WiFi network</ins>

To connect your VSR to your WiFi network, all you need to do is either to click on one of the networks listed at the top or to enter a __Network name (SSID)__, and optionally a __password__ (WPAx). If there is no list displayed, click on "Scan for Networks".

If there are several APs with identical SSID nearby, the VSR will connect to the first one found, which might not be the one with the strongest signal. It is therefore recommended to select the nearest/strongest AP by its BSSID (AP's MAC address, a unique identifier for a specific AP). You can either manually find out your AP's BSSID and enter it or have it filled out automatically: Click "Scan for networks", then "Show all APs". If you click on an AP, its BSSID will be copied into BSSID field in the form below. To see which AP is which, hover over the name to see its BSSID as a tooltip.

##### &#9193; Forget Saved WiFi Network

Checking this box (and clicking SAVE) deletes the currently saved WiFi network (SSID and password as well as static IP data) and reboots the device; it will restart in "access point" (AP) mode. See [here](#connecting-to-a-wifi-network).

##### &#9193; Static IP

By default, the VSR requests an IP address via DHCP. However, you can also configure a static IP for the VSR by entering the IP, netmask, gateway and DNS server. All four fields must be filled for a valid static IP configuration. If you want to stick to DHCP, leave those four fields empty.

##### &#9193; WiFi connection attempts

Number of times the firmware tries to reconnect to a WiFi network, before falling back to AP-mode. See [here](#connecting-to-a-wifi-network)

##### &#9193; Hostname

The device's hostname in the WiFi network. Defaults to 'vsr'. This also is the domain name at which the Web Portal is accessible from a browser in the same local network. The URL of the Web Portal then is http://<i>hostname</i>.local (the default is http://vsr.local).

If you have more than one VSR in your local network, please give them unique hostnames.

_This setting applies to both AP-mode and when your VSR is connected to a WiFi network._ 

##### &#9193; Car mode settings

In Car mode, the device connects to the TCD-AP as configured here instead of the WiFi network configured above. 

Enter your TCD's network name (usually "TCD-AP") in **_Network name (SSID) of TCD-AP_** and the TCD's AP password (if configured on the TCD) in **_Password for TCD-AP_**. 

The **_TCD-AP BSSID_** field is optional for you to fill out. The TCD displays its BSSID (unique access point identifier) on its *WiFi Configuration* page, so you could copy it into this field on your VSR. If the _TCD-AP BSSID_ field is left empty, it will be filled out automatically upon the first successful connection to your TCD in Car Mode. This pairs your VSR to your TCD and avoids connecting to other people's TCDs at meet-ups with other cars nearby.
> If you ever need to connect your VSR to a different TCD (or, for instance, swap out your TCD's circuit board), this field needs to be cleared in order to pair your VSR to the new TCD. Note that if the VSR fails to connect to a BSSID-identified TCD, it will boot into [AP-Mode](#connecting-to-a-wifi-network) ("VSR-AP").

If you want to enter Car mode immediately after saving your settings, check **_Enable car mode now_**. You can also later toggle between Car mode and normal WiFi connection by holding button "9" in Admin button mode.

#### <ins>Settings for AP-mode</ins>

##### &#9193; Network name (SSID) appendix

By default, when your VSR creates a WiFi network of its own ("AP-mode"), this network is named "VSR-AP". In case you have multiple VSRs in your vicinity, you can have a string appended to create a unique network name. If you, for instance, enter "-ABC" here, the WiFi network name will be "VSR-AP-ABC". Characters A-Z, a-z, 0-9 and - are allowed.

##### &#9193; Password

By default, and if this field is empty, the VSR's own WiFi network ("VSR-AP") will be unprotected. If you want to protect your VSR access point, enter your password here. It needs to be 8 characters in length and only characters A-Z, a-z, 0-9 and - are allowed.

If you forget this password and are thereby locked out of your VSR,
- power-down the device,
- press button ```10``` and keep it pressed,
- power-up the device,
- wait until the display shows an animation,
- press button ```9``` twice within 10 seconds (the display will show "RST" after the second press),
- then release button ```10```.

The VSR will boot and start the access point - this once - without a password, thereby giving you an opportunity to connect without a password and to either look up or change said password. When you reboot or power-cycle the VSR, VSR-AP will be password protected again.

##### &#9193; WiFi channel

Here you can select one out of 11 channels or have the VSR choose a random channel for you. The default channel is 1. Preferred are channels 1, 6 and 11.

WiFI channel selection is key for a trouble-free operation. Disturbed WiFi communication can lead to disrupted sequences, packet loss, hanging or freezing props, and other problems. A good article on WiFi channel selection is [here](https://community.ui.com/questions/Choosing-the-right-Wifi-Channel-on-2-4Ghz-Why-Conventional-Wisdom-is-Wrong/ea2ffae0-8028-45fb-8fbf-60569c6d026d).

If a WiFi Scan was done (which can be triggered by clicking "Scan for Networks"), 

- a list of networks is displayed at the top of the page; click "Show All APs" to list all APs including their channel;
- a "proposed channel" is displayed near the "WiFi channel" drop-down, based on a rather simple heuristic. The banner is green when a channel is excellent, grey when it is impeded by overlapping channels, and when that banner is red operation in AP mode is not recommended due to channels all being used.

The channel proposition is based on all WiFi networks found; it does not take non-WiFi equipment (baby monitors, cordless phones, Bluetooth devices, microwave ovens, etc) into account. 

##### &#9193; Power save timer

See [here](#wifi-power-saving-features).

---

### Settings

#### <ins>Basic settings</ins>

##### &#9193; Smooth voltage changes

If this option is checked, the display follows pushwheel changes smoothly, ie in several steps. If this is unchecked, the display follows the pushwheels immediately.

##### &#9193; Voltage fluctuations

If this option is checked, the displayed pushwheel value slightly and randomly fluctuates. If this option is unchecked, the pushwheel value is statically displayed, without any fluctuations.

##### &#9193; Display button mode on power-up

If this is checked, the VSR briefly shows the current [button mode](#button-modes) upon power-up.

##### &#9193; Lights indicate button mode

If this is checked, the button lights permanently reflect the current [button mode](#button-modes), except for _light mode_.

##### &#9193; Play time travel sounds

If other props are connected, they might bring their own time travel sound effects. In this case, you can uncheck this to disable the VSR's own time travel sounds. 

This option only covers sounds played during time travel, not other sound effects.

##### &#9193; Play TCD-alarm sounds

If a TCD is connected via BTTFN or MQTT, the VSR visually signals when the TCD's alarm sounds. If you want the VSR to play an alarm sound, check this option.

##### &#9193; Brightness level

This selects the brightness level for the LED display.

##### &#9193; Screen saver timer

Enter the number of minutes until the Screen Saver should become active when the VSR is idle.

The Screen Saver, when active, disables all lights and the display, until 
- a button on the VSR pressed,
- the time travel button is briefly pressed (the first press when the screen saver is active will not trigger a time travel),
- on a connected TCD, a destination date is entered (only if TCD is wirelessly connected) or a time travel event is triggered (also when wired).

The music player will continue to run.

#### <ins>Music Player settings</ins>

##### &#9193; Music folder

Selects the current music folder, can be 0 through 9. 

This can also be set/changed through a TCD keypad via BTTFN (```8050``` - ```8059```). Such a change will be saved immediately.

#### <ins>Settings for Night Mode</ins>

##### &#9193; Display off

If this is checked, the LED display is switched off in night mode. Otherwise, it will be dimmed.

#### <ins>Settings for temperature display</ins>

##### &#9193; Display in °Celsius

Selects between Fahrenheit and Celsius for temperature display. This setting is used for temperature both from a sensor connected to the VSR as well as temperature transmitted by a TCD.

##### &#9193; Sensor Offset

This offset, which can range from -3.0 to 3.0, is added to the sensor measurement, in order to compensate sensor inaccuracy or suboptimal sensor placement. This offset is only applied to a value read from a sensor connected to the VSR, and ignored when temperature is transmitted from a TCD; the TCD has its own Offset setting which is applied to the temperature reading before transmission.

#### <ins>Settings for BTTFN communication</ins>

##### &#9193; Hostname of TCD

If you want to have your VSR to communicate with a Time Circuits Display wirelessly ("BTTF-Network"), enter the TCD's hostname - usually 'timecircuits' - here. Although specifying the TCD's IP address is supported as well, the hostname is preferred because it makes your setup independent of the network environment.

##### &#9193; Follow TCD fake power

If this option is checked, and your TCD is equipped with a fake power switch, the VSR will also fake-power up/down. If fake power is off, the VSR will be dark and it will ignore all input from buttons.

##### &#9193; Follow TCD night-mode

If this option is checked, and your TCD goes into night mode, the VSR will disable or dim the display and the button lights, and reduce its audio volume.

##### &#9193; TT buttons trigger BTTFN-wide Time Travel

If the VSR is connected to a TCD through BTTFN, this option allows to trigger a synchronized time travel on all BTTFN-connected devices when pressing ```9``` in _Operation_ [button mode](#button-modes) or pressing the Time Travel button, just as if the time travel was triggered by the TCD. If this option is unchecked, these actions only trigger a time travel sequence on the VSR.

##### &#9193; Ignore network-wide TTs

If this is checked, the VSR ignores network-wide (BTTFN, MQTT) time travels. After all, the VSR is never shown in the movies during a time travel, so its behavior is uncertain. If you don't like the made-up time travel sequence, check this option.

#### <ins>Settings for wired connections</ins>

##### &#9193; TCD connected by wire

Check this if you have a Time Circuits Display connected to your VSR by wire. Note that a wired connection only allows for synchronized time travel sequences, no other communication takes place.

While you can connect both a button and the TCD to the "time travel" connector on the VSR, the button should not be pressed when this option is set, as it might yield unwanted effects.

Do NOT check this option if your TCD is connected wirelessly (BTTFN, MQTT).

##### &#9193; TCD signals Time Travel without 5s lead

Usually, the TCD signals a time travel with a 5 second lead, in order to give a prop a chance to play an acceleration sequence before the actual time travel takes place. Since this 5 second lead is unique to CircuitSetup props, and people sometimes want to connect third party props to the TCD, the TCD has the option of skipping this 5 second lead. If that is the case, and your VSR is connected by wire, you need to set this option.

If your VSR is connected wirelessly, this option has no effect.

#### <ins>Other settings</ins>

##### &#9193; Save secondary settings on SD

_Please leave this option checked. It is safe to have this option checked even with no SD card present._

If this is checked, some settings are stored on the SD card. This helps to minimize write operations to the internal flash memory and to prolong the lifetime of your VSR. Apart from Flash Wear, there is another reason for using an SD card for settings: The VSR needs to save data from time to time. Writing data to internal flash memory can cause delays of up to 1.5 seconds, which interrupt sound playback and have other undesired effects.

If you want copy settings from one SD card to another, do as follows:
- With the old SD card still in the slot, enter the Web Portal, turn off _Save secondary settings on SD_, and click "SAVE".
- After the VSR has rebooted, power it down, and swap the SD card for your new one.
- Power-up the VSR, enter the Web Portal, re-enable _Save secondary settings on SD_, and click "SAVE".

##### &#9193; Show update notifications on power-up

If this option is checked and a new firmware version is available, the VSR will briefly show "UPD" upon power-up. If this option is unchecked, this message will not show up.

---

### HA/MQTT Settings

##### &#9193; Home Assistant support (MQTT)

If checked, the VSR will connect to the broker (if configured) and send and receive messages via [MQTT](#home-assistant--mqtt)

##### &#9193; Broker IP[:port] or domain[:port]

The broker server address. Can be a domain (eg. "myhome.me") or an IP address (eg "192.168.1.5"). The default port is 1883. If a different port is to be used, it can be specified after the domain/IP and a colon ":", for example: "192.168.1.5:1884". Specifying the IP address is preferred over a domain since the DNS call adds to the network overhead. ".local" (MDNS) domains are not supported.

##### &#9193; Protocol version

The firmware supports MQTT 3.1.1 and 5.0. There is no difference in features, so there is no advantage in selecting 5.0. This was implemented only for brokers that do not support 3.1.1.

##### &#9193; User[:Password]

The username (and optionally the password) to be used when connecting to the broker. Can be left empty if the broker accepts anonymous logins.

##### &#9193; Publish Music Player status to bttf/vsr/mpstatus

This option enables the Music Player's backchannel. The backchannel carries feedback and status information on the Music Player which can be used to comfortably remote-control the VSR's Music Player through HomeAssistant/MQTT.

This option should be left unchecked if not used.

Backchannel data is sent to _bttf/vsr/mpstatus_ on every change. It can also be triggered at any point by sending ```MP_REQSTATUS``` to _bttf/vsr/cmd_.

The data published on the backchannel is a JSON object, containing the following keys:
- __S__: State. _Value_ can be "P" for playing, "I" for idle, and "O" for off/busy. In 'off' state, the VSR does not take commands.
- __C__: Current track. _Value_ is an unsigned integer >= 0 as a string.
- __F__: First track. This tells the remote control where to start counting track numbers. _Value_ is always 0 (zero) as a string.
- __L__: Last track. This tells the remote control the last and highest possible track number. _Value_ is an unsigned integer >= 0 and <= 999 as a string.
- __V__: Volume. This is an integer as a string. If -1, volume control is unavailable. Otherwise 0-100.
- __SH__: Shuffle. This is an integer as a string, either "0" for 'off', or "1" for 'on'.

Example: ```{"S":"I","C":"1","V":"20","F":"0","L":"67","SH":"0"}```

The backchannel is used/required by the A10001986 [Lou's Cafe Jukebox](https://jb.out-a-ti.me).

<!--
## Appendix B: Firmware Updates for Old Versions

Prior to version 2.00, the firmware consisted of two parts: The main firmware and a sound-pack.

In order to update a VSR with a firmware version below 2.00, these two files are provided in the install/split/ folder and named
- "**vsr-FW-Vx.xxx-XXXX.bin**" and
- "**VSRA-VRxx.bin**".

### Main firmware

To update the main firmware of your VSR 
- enter the [Web Portal](#the-web-portal),
- click on "Update & Upload",
- select the downloaded main firmware file in the _top_ file selector, and
- click on *Update*. 

### Sound-pack

After updating the main firmware, the sound-pack needs to be uploaded.

_Installing/updating the sound-pack requires an [SD card](#initial-configuration)._

To update the sound-pack of your VSR  
- enter the [Web Portal](#the-web-portal),
- click on "Update & Upload",
- select the VSRA-VRxx.bin file in the _top_ file selector, and
- click on *Update*. 
-->

## Appendix B: Display messages

- "LGT": Button mode "Lights"
- "OPR": Button mode "Operation"
- "MUS": Button mode "Musicplayer"
- "ADM": Button mode "Admin"
- "INS" -> "SND" -> "PCK": Please install/update the [sound pack](#sound-pack-installation)
- "ERR": Error while installing the sound-pack. Please try again.
- "IP": IP address is going to be shown.
- "RST": WiFi password cleared; static IP permanently deleted
- "UPD": Firmware update available. Shown briefly at power-up.
- "LOW": Temperature below -99 degrees.
- "HI": Temperature above 999 degrees.
- "SHU": Shuffle mode enabled
- "ORD": Shuffle mode disabled

---
_Text & images: (C) Thomas Winischhofer ("A10001986"). See LICENSE._ Source: https://vsr.out-a-ti.me  
_No generative AI or automated code-completion tools were used in the development of this project._   
_Other props: [Time Circuits Display](https://tcd.out-a-ti.me) ... [Flux Capacitor](https://fc.out-a-ti.me) ... [SID](https://sid.out-a-ti.me) ... [Dash Gauges](https://dg.out-a-ti.me) ... [Remote Control](https://remote.out-a-ti.me) ... [TFC](https://tfc.out-a-ti.me) ... [Jukebox](https://jb.out-a%2dti.me)_
