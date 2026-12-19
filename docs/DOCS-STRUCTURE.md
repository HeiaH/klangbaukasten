# SHROOM · Doku-Struktur (Vorschlag)

Stand 2026-12-16, von Claude. Zur Abstimmung mit HeiaH und Codex (offene Punkte: Q9 in `docs/QUESTIONS.md`).

## Ausgangslage

- `README.md` und `docs/MANUAL.md` beschreiben noch LOOM-8 (Englisch, 1.800 Zeilen, SHROOM kommt nicht vor).
- SHROOM ist über elf Versionsdateien `docs/SHROOM-0xx.md` und vier Themendateien verteilt (`SHROOM-PERFORMANCE`,
  `SHROOM-PANEL`, `SHROOM-LAB`, `SHROOM-LIVE-042`), auf Deutsch, teils mit Englisch gemischt (`SHROOM-NEXT-UX.md`).
- Wer wissen will, wie man SHROOM heute bedient, muss die Versionsdateien der Reihe nach lesen.

## Ziel: drei Ebenen, jede mit einer Aufgabe

| Ebene | Datei | Inhalt | Wer pflegt |
|---|---|---|---|
| Einstieg | `README.md` | Was SHROOM ist, Installer, Emulator, Downloads, Links zu Handbuch und Changelog | bei jedem Release |
| Bedienung | `docs/SHROOM-HANDBUCH.md` (neu) | **Ein** aktuelles Handbuch für alles, was SHROOM anders macht als LOOM-8: Live-Eingabe, Latch, Grundlicht, Performance-Matrix, Throws, WEAVE, Scenes und DROP, Navigation, Themes. Für alles andere Verweis auf `docs/MANUAL.md` | mit jeder Bedienänderung |
| Verlauf | `CHANGELOG.md` (neu) | Fortlaufende Liste pro Version: was neu/geändert/behoben, Commit, Build-ID, Kennung, Hardwarestatus, Speicher vorher/nachher | mit jedem PR |

Dazu bleibt `docs/MANUAL.md` das LOOM-8-Handbuch **unverändert** (wie upstream), damit Updates von LOOM-8 ohne
Konflikte übernommen werden können. Das folgt derselben Regel wie beim Code: SHROOM in eigenen Dateien.

## Was mit den vorhandenen Dateien passiert

Nichts wird gelöscht oder umbenannt.

| Datei | Rolle künftig |
|---|---|
| `docs/SHROOM-03.md` … `SHROOM-047b.md` | Historische Versionsnotizen. Bleiben, werden nicht mehr erweitert. Das Changelog verlinkt sie. |
| `docs/SHROOM-04-LIVE.md`, `SHROOM-LIVE-042.md`, `SHROOM-PERFORMANCE.md`, `SHROOM-LAB.md`, `SHROOM-PANEL.md` | Quellen für das Handbuch. Inhalte wandern schrittweise hinein, die Dateien bleiben als Referenz. |
| `docs/SHROOM-NEXT-UX.md` | Entwurf und Abnahmekriterien für das Bedienkonzept (Entwicklerdoku). |
| `docs/HARDWARE-TEST.md`, `docs/hardware-tests/` | Testprotokolle pro Build. |
| `docs/QUESTIONS.md` | Abstimmung zwischen Claude, Codex und HeiaH. |
| `BUILDING.md`, `LICENSING.md`, `docs/card/`, `docs/superpowers/`, `docs/ux*`, `feedback-*`, `test-plan-*` | Von LOOM-8 geerbt, unverändert. |

Neue Versionen bekommen **keine** eigene `SHROOM-0xx.md` mehr. Stattdessen: Eintrag im Changelog,
Bedienänderungen im Handbuch, Gerätetest in `docs/hardware-tests/`.

Eine Übersicht aller Dateien steht in [docs/README.md](README.md).

## Regeln

1. Jeder PR, der Verhalten, Bedienung, Build oder Tests ändert, ergänzt `CHANGELOG.md` unter „Unveröffentlicht“.
2. Jeder PR, der die Bedienung ändert, ändert auch `docs/SHROOM-HANDBUCH.md`.
3. Ein Firmware-PR nennt den Speicher vorher und nachher (App-Flash frei, SRAM frei). Die PR-Prüfung baut beide
   Varianten; die Zahlen stehen im Build-Log.
4. Beim Release wird „Unveröffentlicht“ zur Version, mit Build-ID, Kennung und Hardwarestatus.
5. Sprache: Handbuch und Changelog auf Deutsch (Entscheidung offen, siehe Q9). Code-Kommentare und Commit-Texte
   bleiben Englisch wie bei LOOM-8.

## Reihenfolge

1. Dieser PR: Konzept, Doku-Übersicht, `CHANGELOG.md` mit den Versionen 0.1 bis 0.4.7b aus den vorhandenen Notizen.
2. Nach Abstimmung: `docs/SHROOM-HANDBUCH.md` aus den Versions- und Themendateien zusammenführen (Claude), von
   Codex auf musikalische Richtigkeit prüfen lassen.
3. `README.md` auf SHROOM umstellen (Claude), Inhalte zu Installer- und Emulator-Links von Codex.
4. Optional: die PR-Prüfung warnt, wenn `app/` geändert wird, aber `CHANGELOG.md` nicht.
