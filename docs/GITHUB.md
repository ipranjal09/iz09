# Development

Clone the project once with Git, then open the sketch in Arduino IDE.

~~~sh
git clone https://github.com/ipranjal09/iz09.git
cd iz09
~~~

After testing changes on the keychain, update CHANGELOG.md and review each file before committing.

~~~sh
git status
git diff
git add firmware/iz09/iz09.ino CHANGELOG.md
git commit -m "Describe the tested changes"
git push
~~~

Use the v1.0.0 tag to find the first build.
