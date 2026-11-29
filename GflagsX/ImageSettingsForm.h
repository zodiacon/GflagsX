#pragma once

#include "resource.h"
#include "FlagStore.h"
#include "Mitigations.h"

//
// The Image tab's settings of the selected image besides its flags: the debugger, the Silent Process Exit, page heap and
// Application Verifier summaries with their Configure buttons, and the mitigation options: the value in hex, DEP's bits as check boxes and each mitigation
// field (Mitigations::Fields) as a combo box, made at run time below them. The hex value and the controls follow each
// other; the value's bits no control shows are kept. OnChanged tells the host of the user's changes.
//
class CImageSettingsForm : public CDialogImpl<CImageSettingsForm> {
public:
	enum { IDD = IDD_IMAGESETTINGS };

	// shows the image's settings: not a change
	void SetSettings(FlagStore::ImageSettings const& settings);
	// the debugger and the mitigation options as shown (the rest stays)
	void GetSettings(FlagStore::ImageSettings& settings) const;
	void SetSilentProcessExitText(std::wstring const& text);
	// the page heap and verifier settings as edited (their dialogs'): written with the rest on Apply
	FlagStore::PageHeapSettings const& GetPageHeap() const;
	void SetPageHeap(FlagStore::PageHeapSettings const& settings);
	FlagStore::VerifierSettings const& GetVerifier() const;
	void SetVerifier(FlagStore::VerifierSettings const& settings);
	// no image selected: empty and disabled
	void Enable(bool enable);
	// the form's and its controls' font: they're sized and placed for it, as the dialog manager does for the template's
	void ApplyFont(HFONT font);
	// the size the controls need (the host's pane can be smaller)
	CSize GetIdealSize() const;

	std::function<void()> OnChanged;
	std::function<void()> OnSilentProcessExit;
	std::function<void()> OnPageHeap;
	std::function<void()> OnVerifier;

	BEGIN_MSG_MAP(CImageSettingsForm)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		COMMAND_HANDLER(IDC_DEBUGGER, EN_CHANGE, OnDebuggerChanged)
		COMMAND_ID_HANDLER(IDC_DEBUGGER_BROWSE, OnBrowseDebugger)
		COMMAND_HANDLER(IDC_MITIGATIONS, EN_KILLFOCUS, OnValueKillFocus)
		COMMAND_ID_HANDLER(IDOK, OnEnter)
		COMMAND_ID_HANDLER(IDCANCEL, OnEscape)
		COMMAND_RANGE_CODE_HANDLER(IDC_DEP, IDC_DEP_ATL, BN_CLICKED, OnBitClicked)
		COMMAND_RANGE_CODE_HANDLER(IDC_FIELD_FIRST, IDC_FIELD_FIRST + 49, CBN_SELCHANGE, OnFieldChanged)
		COMMAND_ID_HANDLER(IDC_SILENTEXIT, OnSilentExit)
		COMMAND_ID_HANDLER(IDC_PAGEHEAP, OnPageHeapButton)
		COMMAND_ID_HANDLER(IDC_VERIFIER, OnVerifierButton)
	END_MSG_MAP()

// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)

private:
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnDebuggerChanged(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBrowseDebugger(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnValueKillFocus(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	// Enter in the hex value takes it (the frame's dialog navigation sends IDOK), Escape puts the value back
	LRESULT OnEnter(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnEscape(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBitClicked(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnFieldChanged(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnSilentExit(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnPageHeapButton(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnVerifierButton(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);

	// a control's place in dialog units (fractions kept), which scale with the font
	struct Place {
		HWND Control;
		double X, Y, Width, Height;
	};

	// the places of the controls as OnInitDialog left them
	void SavePlaces();
	// the controls from m_Mitigations
	void ShowMitigations();
	// the hex text as the value, if it's one; otherwise it goes back to the value
	void TakeValueText();
	void Changed();

	Mitigations::Options m_Mitigations;
	FlagStore::PageHeapSettings m_PageHeap;
	FlagStore::VerifierSettings m_Verifier;
	CSize m_IdealSize;
	std::vector<Place> m_Places;
	double m_Width{ 0 }, m_Height{ 0 };		// the form's, in dialog units
	bool m_Updating{ false };	// setting the controls: no changes to tell
};
