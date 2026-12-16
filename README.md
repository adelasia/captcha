# captcha

Captcha is a DayZ anti-cheat mod. It asks players for a 2-digit code before they join, and the digits disappear when texture LOD bias is raised.

**Tested on DayZ 1.30.164.484** at 3840x2160, with Captcha as the only mod on the server and client. The digits were clear at default texture LOD bias and hidden at +3.5 in the test setup.

## How it works

- On connect, the client shows a 2-digit code before joining.
- Players type it with the on-screen keypad or the keyboard.
- A wrong code brings new numbers. After 3 wrong tries, the game quits.
- The check shows once per game session, until the client restarts.
- The digits are a normal texture. As texture LOD bias rises, they blur, then fade out, so the code can't be read.

<table>
  <tr>
    <td width="50%"><img src="screenshots/screenshot1.png" alt="Captcha card with the code 72 visible at default LOD bias" width="100%"/></td>
    <td width="50%"><img src="screenshots/screenshot2.png" alt="Captcha card with a blank code slip at raised LOD bias" width="100%"/></td>
  </tr>
  <tr>
    <td align="center"><b>Default LOD bias (±0)</b></td>
    <td align="center"><b>Raised LOD bias (+3.5)</b></td>
  </tr>
</table>

The threshold varies by resolution. If the digits don't show at default bias, please report your resolution, GPU, and driver version in an issue.

## Why do I need this?

Raising texture LOD bias, for example with NVIDIA Profile Inspector, thins out grass and ground cover. Players hiding in it become easy to spot.

<table>
  <tr>
    <td width="33%"><img src="screenshots/screenshot3.png" alt="Normal LOD bias" width="100%"/></td>
    <td width="33%"><img src="screenshots/screenshot4.png" alt="LOD bias +3" width="100%"/></td>
    <td width="33%"><img src="screenshots/screenshot5.png" alt="LOD bias +12" width="100%"/></td>
  </tr>
  <tr>
    <td align="center"><b>Normal LOD bias (±0)</b></td>
    <td align="center"><b>High LOD bias (+3)</b></td>
    <td align="center"><b>Higher LOD bias (+12)</b></td>
  </tr>
</table>

The older, widely used [Anti-NVIDIA Inspector mod](https://steamcommunity.com/sharedfiles/filedetails/?id=3450236236) no longer hides its numbers when texture LOD bias is raised. Captcha is a separate mod whose digits fade out when the bias is raised far enough.

## Install

This repository contains source code. Build `@captcha` with DayZ Tools (AddonBuilder), or install the packaged mod from [Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3760530452).

### Server

1. Add `@captcha` to your server's `-mod` list.
2. Copy `captcha.bikey` from `@captcha/keys/` into the server's `keys/` folder. The signing key was rotated on 2026-12-16, so replace any older `captcha.bikey` or `adelasia.bikey`.
3. Set `verifySignatures = 2` in `serverDZ.cfg`.

### Client

Enable `@captcha` in the DayZ Launcher or DZSA before joining a server that requires it.

A self-built `@captcha` folder needs:

```
@captcha/
  addons/captcha.pbo
  addons/captcha.pbo.captcha.bisign
  keys/captcha.bikey
```

## Feedback

[Report a bug](https://github.com/adelasia/captcha/issues) or [start a discussion](https://github.com/adelasia/captcha/discussions).

[Obscura](https://github.com/adelasia/obscura) is a separate, optional companion mod. It was not part of this test.

## License

[CC BY-NC 4.0](LICENSE.txt), by adelasia. Forks and redistributions must credit adelasia and comply with the license.
