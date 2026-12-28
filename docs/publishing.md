# Publish on GitHub

Owner: [tahmin-siam009](https://github.com/tahmin-siam009)

Recommended repository name: `ESP8266-WiFi-RC-Car`

Description: ESP8266 NodeMCU Wi-Fi RC car with browser-based driving, PWM speed control, OLED feedback, and a remote horn.

Suggested topics: `esp8266`, `nodemcu`, `arduino`, `robotics`, `iot`, `rc-car`, `embedded-systems`, `l298n`, `oled`, `wifi`.

1. Extract the repository ZIP and open the extracted **ESP8266-WiFi-RC-Car** directory.
2. On [GitHub's new repository page](https://github.com/new), choose your account and the recommended repository name. Choose Public if you want a portfolio project.
3. Leave the options to add a README, .gitignore and license unchecked: these are already included.
4. In the extracted directory, open Git Bash (Windows) or Terminal (macOS/Linux). If Git prompts for identity, configure your own name and email or GitHub noreply address.
5. Review the files, including the original sketch, and ensure the Wi-Fi credentials remain placeholders. Then run:

```bash
git init
git add .
git status
git commit -m "Initial release: ESP8266 Wi-Fi RC car"
git branch -M main
git remote add origin https://github.com/tahmin-siam009/ESP8266-WiFi-RC-Car.git
git push -u origin main
```

If prompted, authenticate using your own GitHub account via the provided credential flow. Do not paste a token or password into the repository or chat.

6. Refresh the new repository page; verify that photos, diagrams and documentation render. Add the description and topics using the About settings.
7. Add an actual driving demo video and recorded hardware test results later, then optionally tag a release such as v1.0.0.

If a repository already exists under this name, inspect it before pushing; do not force-push or overwrite its history.

Reference: [GitHub documentation for importing local code](https://docs.github.com/en/migrations/importing-source-code/using-the-command-line-to-import-source-code/adding-locally-hosted-code-to-github).
