This document describes noteworthy specifics about DB50X (or DB48X) on Android.

The screenshots below are based on a Google Pixel 10 with Android version = 17.
There is near to complete confirmation that things work as described on a
Samsung Galaxy S20 with Android version = 13 and an S10e with Android version = 12.
There is partial confirmation of things working on a Samsung Galaxy Note 9 with Android version = 10.
It even works as an Android App on a Chromebook.
YMMV.

Part of what is described here may not be released yet.
Development continues (after v0.10.0) and hopefully makes it to the next release.

# Use of files

DB48X comes with a set of configuration, help and (library) rpl program files.
You can add your own programs.
You can `Store` stack objects in a file and can `Recall` an object from a file to the stack.

You can work on or with those files with your Android device or your computer.


DB50X in general uses the Qt AppDataLocation.
On Android GenericDataLocation is used.
The former is only accessible by the App.
The latter is slightly less restricted and also accessible over USB by a PC.

## On your Android device

The location of these files on Android is `.../Android/data/org.db50x/files/`.
Unfortunately the Android `Files` App doesn't allow you to see or access that directory
as is shown in the screenshot below.
The message is incorrect.
There is a lot there.
The Android `Files` App is just not allowed to show it.

<img src="images_ANDROID.md/Files.png" width="40%">

Note that the screenshots here show a relevant state in the process.
At the top of the screenshot there are a few lines that show where this is in the file structure.
How you get there from activating the App, will require some navigation tapping.
That is not shown or described here in detail.

You need another File Manager App, like `Cx File Explorer`,
that does have permissions to access `.../Android/data/`.
Even `Cx File Explorer` is restricted.
It does show the content of  `.../Android/data/`.
It does allow to navigate to and to enter `.../Android/data/org.db50x`.
Then it can't go further as shown in the first screenshot below.
But it does provide a way out via `System File Manager`.
That does give you access to  `.../Android/data/org.db50x/files/` as shown in the second screenshot below..

<img src="images_ANDROID.md/Cx_File_Explorer.png" width="40%">
<img src="images_ANDROID.md/System_File_Manager.png" width="40%">

With the `System File Manager` App you can work on or with the DB50X files.
You can e.g. copy files to or from your Google Drive.
You could backup and restore your files.


## With a computer

With the appropriate settings you can use your computer's file manager to work with the files.
The exact settings differ for different versions of Android
(see [settings](https://www.google.com/search?q=android+how+to+enable+file+transfer+with+a+computer+over+USB)).
If you do not enable "File transfer" (or similar) your computer will show no files.

You could edit configuration files.
You could add your own rpl program files.
Last but not least, you could make a backup of anything you need to keep.

The partial screenshot below shows the use of the Dolphin file manager on Linux.
From the root of the Android device, `Pixel 10` here,
the path to the relevant files, as shown at the top, is followed.

<img src="images_ANDROID.md/Dolphin.png" width="100%">


## state or keymap files

State files reside in `.../state/*.48S`, keymap files in `.../config/*.48k`.
From the system menu you can Load, Save or Merge a state file or you can Load a keymap.
Those operations require selecting or specifying a file through the `File selector` dialog.
There is also some automatic under the hood handling of such files.

The `File selector` has similar problems as the `Files` App (see above).
It is not allowed to access `.../Android/data/org.db50x/files/`.
So it can't give you the opportunity to select files there.
The `File selector` opens in an other location, often the `Download` location.


### Save State

The `Save State` operation from the system menu calls the `File selector`.
It allows you to specify a name for the state file.
The default is a_file_name with the extension 48S
as shown in the screenshot below.

<img src="images_ANDROID.md/Save_State.png" width="40%">

You tap the SAVE button.
Android then immediately creates an empty file with that name in the current location.

DB50X takes over.
It takes the complete basename of the specified file and enforces the extension.
It then saves the state,
not in the file that Android created
but in a file in the appropriate directory.
A message about the used file is presented
as shown in the screenshot below.

<img src="images_ANDROID.md/Using_file.png" width="40%">


### Load State, Merge State or Load keymap

The `Load State` operation from the system menu calls the `File selector`.
It allows you to select a file
as shown in the screenshot below.

<img src="images_ANDROID.md/Load_State.png" width="40%">

Note that the a_file_name.48S shown in the above screenshot is empty.
That doesn't matter, only its name is relevant (see below).

You select the wanted file.

DB50X takes over.
It takes the name of the selected file and reads the state,
not from the selected file
but from a file with the same name in the appropriate directory.
A message about the used file is presented.

If you want to read a state or keymap file, you know exists,
but for which there is no entry to select in `Download`,
you can create one with the `Files` App.
Try to `Merge State` Demo.48S that way.

The `Merge State` and `Load keymap` operations work similarly.


## Automatic save of state

If the App is suspended Android may terminate it.
Android does not take care of the state.
You could loose important state information (stack, variables ...) that way.
To prevent that, the App automatically saves the state whenever the App is hidden or suspended.
This emulates the keeping of the state when you switch off a DM42(n) / DM32.

If the state is large, saving it can take some time.
Android could then terminate the App before the save is complete.
An incomplete state may turn out to be a corrupt / unloadable state.
To mitigate that risc the automatic save is to a temporary file.
Finally the temporary file will be renamed to the state file.
If the App doesn't get through the rename, the previous state file will still be there.

If you have a large state, it is advised to purposely save it.

# Install

DB48X is not available in the Google Play Store.
The project's github pipeline does build .aab files.
But these are not uploaded to the store.

The pipeline also builds .apk files.
The intent is to provide those as a release asset.
Android users can then, on their Android device, download the .apk file and sideload / install it.

<div align="center">
Warning
</div>

A new installation or update will, at first launch
(depending on the presence and content of the `.assests-version` file)
copy a new version of the released files over the existing ones.
If you have made changes to any of those files, those changes will be lost.
If you need to keep those changes, you should backup the changed files before you install a new version of the App.
After the installation you can reapply the changes.
Do not replace a new configuration file with your own older one.
There may be release related changes which should be kept.
Merge your changes into the new file.

Files that you have added are (in general) safe.
Screenshots you have made in `.../screens`, objects you saved in a file in `.../data`
or state files you saved in `.../state` are safe.
So your state is safe!


# Build

The easiest way might be to clone the github repository and use the Actions in your clone.

This description, to build locally, is based on Fedora 45 with J(ava) D(evelopment) K(it) version 25.
Other versions might work. 
YMMV.

Setup your environment to build the simulator first.

Then setup an Android environment (see the commands below).
Create a separate directory `${HOME}/Android` where you keep all the needed stuff.
To install `Qt` you first need to install `aqt`.
Do that with `pip`.
Do that in a separate python environment.
Download and install the Android command-line tools.
The tools need to be moved to the `.../latest` directory.
With `sdkmanager` accept the licenses.
Install the Android S(oftware) D(evelopment) K(it) and the N(ative) D(evelopment) K(it).
```
cd
mkdir Android
cd Android

python -m venv ./venv
./venv/bin/pip install aqtinstall==3.3.*
./venv/bin/aqt install-qt Linux android 6.12.0 android_arm64_v8a -m qtmultimedia -O ~/Android/Qt --autodesktop

wget https://dl.google.com/android/repository/commandlinetools-linux-15859902_latest.zip
unzip commandlinetools-linux-15859902_latest.zip .
mv cmdline-tools _cmdline-tools
mkdir -p cmdline-tools/latest
mv _cmdline-tools/* cmdline-tools/latest
rmdir _cmdline-tools

yes | ~/Android/cmdline-tools/latest/bin/sdkmanager --sdk_root=${HOME}/Android/sdk --licenses
cmdline-tools/latest/bin/sdkmanager --sdk_root=${HOME}/Android/sdk "platform-tools" "platforms;android-36" "build-tools;36.0.0" "ndk;27.2.12479018"
```

Assure the 5 shell variables are set with the right values and exported.
The Makefile will otherwise user other default values which may differ from those setup above.
That is bound to lead to errors.
```
export ANDROID_JAVA_HOME=/usr/lib/jvm/java-openjdk
export ANDROID_NDK_ROOT=~/Android/sdk/ndk/27.2.12479018
export ANDROID_QT_BASE=~/Android/Qt/6.12.0
export ANDROID_SDK_ROOT=~/Android/sdk

export JAVA_HOME=/usr/lib/jvm/java-openjdk

cd ~/db48x
make android
make color-dm32-android
```

If all goes well, you will have `android/db48x/db48x-debug.apk` and `android/db50x/db50x-debug.apk`.
