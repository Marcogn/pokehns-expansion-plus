#ifndef GUARD_UI_STAT_EDITOR_H
#define GUARD_UI_STAT_EDITOR_H

// EV/IV editor (docs/plans/ev-editor.md). Full-screen, opened from a script:
// special OpenStatEditor with VAR_0x8004 = party slot (from ChoosePartyMon)
// and VAR_0x8005 = TRUE for the EV-only mode (IVs shown but locked), then
// waitstate. It returns to the field and resumes the script.
void OpenStatEditor(void);

#endif // GUARD_UI_STAT_EDITOR_H
