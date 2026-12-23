# SIMITAR releases and their lemurs

Each release of SIMITAR is named after a lemur species. The releases of
the prototype took their names from the genus
[*Eulemur*](https://pt.wikipedia.org/wiki/Eulemur), the "true lemurs";
the release that closes the project, v1, will be named after the most
famous lemur of all, the ring-tailed lemur, *Lemur catta*. The complete
list of species is in Wikipedia's
[list of lemur species](https://en.wikipedia.org/wiki/List_of_lemur_species).

The release notes of v0.5.0.0 onward are in
[`ReleaseNotes.md`](../ReleaseNotes.md); the earlier ones are on the
[GitHub releases page](https://github.com/AndersonPaschoalon/Simitar/releases).

| Version | Species | Common name | Date | Photo | Release |
|---|---|---|---|---|---|
| v1.0.0.0 (planned) | *Lemur catta* | [Ring-tailed lemur](https://en.wikipedia.org/wiki/Ring-tailed_lemur) | — | <img src="Figures/Releases/ring-tailed-lemur.jpg" width="160"> | The release that closes the project. |
| v0.5.0.0 | *Eulemur sanfordi* | [Sanford's brown lemur](https://en.wikipedia.org/wiki/Sanford%27s_brown_lemur) | 2026-12 | <img src="Figures/Releases/eulemur-sanfordi.jpg" width="160"> | Closing refactoring: CMake and uv build, fixes of the trace analyzer, libtins generator driven by the stochastic models. |
| v0.4.2 | *Eulemur rubriventer* | [Red-bellied lemur](https://en.wikipedia.org/wiki/Red-bellied_lemur) | 2017-11-06 | <img src="Figures/Releases/_MG_6275edited1RedBelliedLemur-X2.jpg" width="160"> | The version used in the master's thesis. |
| v0.4.1 | *Eulemur mongoz* | [Mongoose lemur](https://en.wikipedia.org/wiki/Mongoose_lemur) | 2017-10-24 | <img src="Figures/Releases/31919641-b0c1caca-b842-11e7-83ba-465807366d01.jpg" width="160"> | First complete release: sniffer, database, trace analyzer and generator. |
| v0.3.4 | *Eulemur macaco* | [Black lemur](https://en.wikipedia.org/wiki/Black_lemur) | 2017-08-23 | <img src="Figures/Releases/29639572-94504628-8831-11e7-9462-0c806018ab8c.jpg" width="160"> | Last version of MesserTG, renamed SIMITAR. |
| v0.3.3 | *Eulemur fulvus* | [Common brown lemur](https://en.wikipedia.org/wiki/Common_brown_lemur) | 2017-07-18 | <img src="Figures/Releases/28328209-23a4c9e4-6bbc-11e7-829e-cab7dc28bc73.jpg" width="160"> | Trace analyzer algorithms and the sniffer complete. |
| v0.3.2 | *Eulemur flavifrons* | [Blue-eyed black lemur](https://en.wikipedia.org/wiki/Blue-eyed_black_lemur) | 2017-05-10 | <img src="Figures/Releases/ade05c76-358a-11e7-84ee-7ae9fc0c8688.jpg" width="160"> | The `calcOnOff` algorithm for the on/off periods. |
| v0.3.1 | *Eulemur coronatus* | [Crowned lemur](https://en.wikipedia.org/wiki/Crowned_lemur) | 2017-04-30 | <img src="Figures/Releases/f090a340-2d4d-11e7-8292-fd4f42fe82dd.jpg" width="160"> | Inter-packet models by linear regression, gradient descent and maximum likelihood; packet-size models. |
| v0.2.2 | *Eulemur collaris* | [Collared brown lemur](https://en.wikipedia.org/wiki/Collared_brown_lemur) | 2017-04-30 | <img src="Figures/Releases/b414e040-2d50-11e7-802f-1db6c860ac67.jpg" width="160"> | Automated tests. |
| v0.2.1 | *Eulemur albifrons* | [White-headed lemur](https://en.wikipedia.org/wiki/White-headed_lemur) | 2017-04-30 | <img src="Figures/Releases/c6ea5908-2d4f-11e7-809b-4be175440059.jpg" width="160"> | Backup version. |
| v0.2 | *Eulemur cinereiceps* | [Gray-headed lemur](https://en.wikipedia.org/wiki/Gray-headed_lemur) | 2016-11-29 | <img src="Figures/Releases/8b8c31e6-2d50-11e7-8b18-3b6161f31ffa.jpg" width="160"> | Inter-packet times modeled by eight stochastic functions. |

**Version numbers.** Until v0.4.2, the tags had two or three numbers.
From v0.5.0.0 on, they follow the four-number scheme `vX.Y.Z.W` of
`ReleaseNotes.md`.

**Photo credits.** The photos of v0.2 to v0.4.2 are those published with
each release on GitHub. The photos of *Eulemur sanfordi* and *Lemur catta*
are by Charles J. Sharp, from Wikimedia Commons, under the
[CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) license:
[*Eulemur sanfordi*](https://commons.wikimedia.org/wiki/File:Sanford%27s_brown_lemur_(Eulemur_sanfordi)_male.jpg)
and [*Lemur catta*](https://commons.wikimedia.org/wiki/File:Ring-tailed_lemur_(Lemur_catta).jpg),
reduced to 500 pixels wide.
