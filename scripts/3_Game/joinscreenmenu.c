// captcha — adelasia — CC BY-NC 4.0
class JoinScreenMenu extends UIScriptedMenu
{
	private int m_ExpectedCode;
	private string m_CodeValue;
	private bool m_InputFocused;
	private bool m_QuitHovered;
	private bool m_ConfirmHovered;
	private bool m_QuitConfirmHovered;
	private bool m_Joining;
	protected Widget m_CaptchaCard;
	protected Widget m_InputField;
	protected Widget m_InputWrap;
	protected TextWidget m_FailLabel;
	protected EditBoxWidget m_CodeDisplay;
	protected TextWidget m_InputValueLabel;
	protected Widget m_ConfirmButton;
	protected Widget m_QuitButton;
	protected TextWidget m_QuitWarningLabel;
	protected Widget m_QuitConfirmButton;
	protected TextWidget m_QuitConfirmButtonLabel;
	protected TextWidget m_ConfirmButtonLabel;
	protected TextWidget m_QuitButtonLabel;
	protected TextWidget m_TriesLabel;
	protected Widget m_JoiningBar;
	protected Widget m_KeyClear;
	protected TextWidget m_KeyClearLabel;
	protected ref array<Widget> m_DigitKeys;
	protected Widget m_HoveredKey;

	// Palette, shared with the HTML mockup.
	static const int COLOR_CLEAR = 0x00000000;
	static const int COLOR_CARD = 0xF0181818;
	static const int COLOR_LINE = 0x1AFFFFFF;
	static const int COLOR_FIELD = 0xFF0E0E0E;
	static const int COLOR_RAISED = 0xFF262626;
	static const int COLOR_RAISED_HOVER = 0xFF303030;
	static const int COLOR_TEXT = 0xFFE8E6E1;
	static const int COLOR_MUTED = 0xFF8C8A85;
	static const int COLOR_BONE = 0xFFD8D3C6;
	static const int COLOR_BONE_HOVER = 0xFFE8E4D9;
	static const int COLOR_INK = 0xFF121212;
	static const int COLOR_ERROR = 0xFFF0524D;

	void JoinScreenMenu() {}

	void ~JoinScreenMenu() {}

	override void OnShow()
	{
		super.OnShow();
		PPEffects.SetBlurMenu(0.5);
		GetGame().GetInput().ChangeGameFocus(1);
		SetFocus(layoutRoot);
		GetGame().GetCallQueue(CALL_CATEGORY_GUI).CallLater(EnforceInputLimitTick, 50, true);
	}

	override void OnHide()
	{
		GetGame().GetCallQueue(CALL_CATEGORY_GUI).Remove(EnforceInputLimitTick);
		super.OnHide();
		PPEffects.SetBlurMenu(0);
		GetGame().GetInput().ResetGameFocus();
		g_Game.ClearJoinHudDigits();
	}

	override Widget Init()
	{
		layoutRoot = GetGame().GetWorkspace().CreateWidgets("captcha/gui/layouts/join_screen_dialog.layout");

		m_CaptchaCard = layoutRoot.FindAnyWidget("CaptchaCard");
		m_InputField = layoutRoot.FindAnyWidget("InputField");
		m_InputWrap = layoutRoot.FindAnyWidget("InputWrap");
		m_FailLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("FailLabel"));
		m_CodeDisplay = EditBoxWidget.Cast(layoutRoot.FindAnyWidget("CodeDisplay"));
		m_InputValueLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("InputValueLabel"));
		m_ConfirmButton = layoutRoot.FindAnyWidget("ConfirmButton");
		m_QuitButton = layoutRoot.FindAnyWidget("QuitButton");
		m_QuitWarningLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("QuitWarningLabel"));
		m_QuitConfirmButton = layoutRoot.FindAnyWidget("QuitConfirmButton");
		m_QuitConfirmButtonLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("QuitConfirmButtonLabel"));
		m_ConfirmButtonLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("ConfirmButtonLabel"));
		m_QuitButtonLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("QuitButtonLabel"));
		m_TriesLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("TriesLabel"));
		m_JoiningBar = layoutRoot.FindAnyWidget("JoiningBar");
		m_KeyClear = layoutRoot.FindAnyWidget("KeyClear");
		m_KeyClearLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("KeyClearLabel"));

		m_DigitKeys = new array<Widget>;
		for (int i = 0; i < 10; i++)
			m_DigitKeys.Insert(layoutRoot.FindAnyWidget("Key" + i.ToString()));

		m_CodeValue = string.Empty;
		m_InputFocused = false;
		ApplyThemeColors();
		ApplyInputColors();
		ApplyButtonColors();
		UpdateCodeDisplay();
		HideFailMessage();
		HideQuitConfirm();

		return layoutRoot;
	}

	override bool OnClick(Widget w, int x, int y, int button)
	{
		super.OnClick(w, x, y, button);

		if (m_Joining)
			return false;

		// Keypad presses are handled once, in OnMouseButtonDown.
		if (IsKeypadWidget(w))
			return true;

		if (!IsQuitButtonWidget(w))
			HideQuitConfirm();

		if (IsInputAreaWidget(w))
		{
			SetInputFocus();
			return true;
		}

		if (m_InputFocused)
			ClearInputFocus();

		if (IsQuitButtonWidget(w))
		{
			ShowQuitConfirm();
			return true;
		}

		if (IsQuitConfirmButtonWidget(w))
		{
			CancelJoin();
			return true;
		}

		if (IsConfirmButtonWidget(w))
		{
			TryConfirmCode();
			return true;
		}

		return false;
	}

	override bool OnMouseButtonDown(Widget w, int x, int y, int button)
	{
		if (m_Joining)
			return super.OnMouseButtonDown(w, x, y, button);

		if (button == MouseState.LEFT)
		{
			int digit = GetDigitKey(w);
			if (digit >= 0)
			{
				HideQuitConfirm();
				PressDigit(digit);
				return true;
			}

			if (w == m_KeyClear)
			{
				HideQuitConfirm();
				ClearCodeInput();
				SetInputFocus();
				return true;
			}

			if (IsInputAreaWidget(w))
			{
				SetInputFocus();
				return true;
			}

			if (m_InputFocused)
				ClearInputFocus();

			if (!IsQuitButtonWidget(w))
				HideQuitConfirm();

			if (IsQuitButtonWidget(w))
			{
				ShowQuitConfirm();
				return true;
			}

			if (IsQuitConfirmButtonWidget(w))
			{
				CancelJoin();
				return true;
			}

			if (IsConfirmButtonWidget(w))
			{
				TryConfirmCode();
				return true;
			}
		}

		return super.OnMouseButtonDown(w, x, y, button);
	}

	override bool OnMouseEnter(Widget w, int x, int y)
	{
		super.OnMouseEnter(w, x, y);

		if (IsQuitButtonWidget(w))
		{
			m_QuitHovered = true;
			ApplyButtonColors();
		}

		if (IsConfirmButtonWidget(w) && !m_Joining)
		{
			m_ConfirmHovered = true;
			ApplyButtonColors();
		}

		if (IsQuitConfirmButtonWidget(w) && !m_Joining)
		{
			m_QuitConfirmHovered = true;
			ApplyButtonColors();
		}

		if (IsKeypadWidget(w) && !m_Joining)
		{
			m_HoveredKey = w;
			ApplyButtonColors();
		}

		return false;
	}

	override bool OnMouseLeave(Widget w, Widget enterW, int x, int y)
	{
		super.OnMouseLeave(w, enterW, x, y);

		if (IsQuitButtonWidget(w) && !IsQuitButtonWidget(enterW))
		{
			m_QuitHovered = false;
			ApplyButtonColors();
		}

		if (IsConfirmButtonWidget(w) && !IsConfirmButtonWidget(enterW) && !m_Joining)
		{
			m_ConfirmHovered = false;
			ApplyButtonColors();
		}

		if (IsQuitConfirmButtonWidget(w) && !IsQuitConfirmButtonWidget(enterW) && !m_Joining)
		{
			m_QuitConfirmHovered = false;
			ApplyButtonColors();
		}

		if (w == m_HoveredKey && enterW != m_HoveredKey)
		{
			m_HoveredKey = null;
			ApplyButtonColors();
		}

		return false;
	}

	override bool OnKeyDown(Widget w, int x, int y, int key)
	{
		if (m_Joining)
			return super.OnKeyDown(w, x, y, key);

		if (key == KeyCode.KC_RETURN)
		{
			TryConfirmCode();
			return true;
		}

		bool handled = super.OnKeyDown(w, x, y, key);
		UpdateCodeDisplay();
		return handled;
	}

	override bool OnChange(Widget w, int x, int y, bool finished)
	{
		bool handled = super.OnChange(w, x, y, finished);
		UpdateCodeDisplay();
		if (finished && w == m_CodeDisplay)
		{
			TryConfirmCode();
			return true;
		}
		return handled;
	}

	private bool IsInputAreaWidget(Widget w)
	{
		if (!w)
			return false;

		return w == m_InputField || w == m_InputWrap || w == m_CodeDisplay;
	}

	private void SetInputFocus()
	{
		m_InputFocused = true;
		if (m_CodeDisplay)
			SetFocus(m_CodeDisplay);
		else
			SetFocus(layoutRoot);
		ApplyInputColors();
		UpdateCodeDisplay();
	}

	private void ClearInputFocus()
	{
		m_InputFocused = false;
		ApplyInputColors();
		UpdateCodeDisplay();
	}

	private void ApplyThemeColors()
	{
		if (m_CaptchaCard)
			m_CaptchaCard.SetColor(COLOR_CARD);

		if (m_FailLabel)
			m_FailLabel.SetColor(COLOR_ERROR);

		if (m_QuitWarningLabel)
			m_QuitWarningLabel.SetColor(COLOR_ERROR);
	}

	// InputField is the 1px border around InputWrap. It stays the same faint line in every state.
	private void ApplyInputColors()
	{
		if (m_InputField)
			m_InputField.SetColor(COLOR_LINE);
		if (m_InputWrap)
			m_InputWrap.SetColor(COLOR_FIELD);
		if (m_CodeDisplay)
			m_CodeDisplay.SetColor(COLOR_TEXT);
	}

	private bool IsConfirmButtonWidget(Widget w)
	{
		return w == m_ConfirmButton || w == m_ConfirmButtonLabel;
	}

	private bool IsQuitButtonWidget(Widget w)
	{
		return w == m_QuitButton || w == m_QuitButtonLabel;
	}

	private bool IsQuitConfirmButtonWidget(Widget w)
	{
		return w == m_QuitConfirmButton || w == m_QuitConfirmButtonLabel;
	}

	// Key0..Key9 sit at index 0..9, so the index is the digit. -1 if w is not a digit key.
	private int GetDigitKey(Widget w)
	{
		if (!w || !m_DigitKeys)
			return -1;

		return m_DigitKeys.Find(w);
	}

	private bool IsKeypadWidget(Widget w)
	{
		return w && (w == m_KeyClear || GetDigitKey(w) >= 0);
	}

	private void PressDigit(int digit)
	{
		UpdateCodeDisplay();
		if (m_CodeValue.Length() >= 2)
			return;

		m_CodeValue += digit.ToString();
		if (m_CodeDisplay)
			m_CodeDisplay.SetText(m_CodeValue);
		SetInputFocus();
	}

	private void ApplyButtonColors()
	{
		if (m_Joining)
			return;

		ApplyMenuButtonStyle(m_ConfirmButton, m_ConfirmButtonLabel, m_ConfirmHovered, COLOR_BONE, COLOR_BONE_HOVER, COLOR_INK);
		ApplyMenuButtonStyle(m_QuitConfirmButton, m_QuitConfirmButtonLabel, m_QuitConfirmHovered, COLOR_RAISED, COLOR_RAISED_HOVER, COLOR_ERROR);
		ApplyMenuButtonStyle(m_KeyClear, m_KeyClearLabel, m_KeyClear == m_HoveredKey, COLOR_RAISED, COLOR_RAISED_HOVER, COLOR_MUTED);

		if (m_DigitKeys)
		{
			foreach (Widget digitKey : m_DigitKeys)
				ApplyMenuButtonStyle(digitKey, null, digitKey == m_HoveredKey, COLOR_RAISED, COLOR_RAISED_HOVER, COLOR_TEXT);
		}

		// "Quit game" is a text link: no fill, the text brightens on hover.
		if (m_QuitButton && m_QuitButtonLabel)
		{
			m_QuitButton.SetColor(COLOR_CLEAR);
			if (m_QuitHovered)
				m_QuitButtonLabel.SetColor(COLOR_TEXT);
			else
				m_QuitButtonLabel.SetColor(COLOR_MUTED);
		}
	}

	private void ApplyMenuButtonStyle(Widget btn, TextWidget label, bool hovered, int bg, int bgHover, int text)
	{
		if (!btn || IsWidgetDisabled(btn))
			return;

		if (hovered)
			btn.SetColor(bgHover);
		else
			btn.SetColor(bg);

		if (label)
			label.SetColor(text);
	}

	private bool IsWidgetDisabled(Widget w)
	{
		return w && (w.GetFlags() & WidgetFlags.DISABLED);
	}

	private string GetCodeText()
	{
		UpdateCodeDisplay();
		return m_CodeValue;
	}

	private void ClearCodeInput()
	{
		m_CodeValue = string.Empty;
		if (m_CodeDisplay)
			m_CodeDisplay.SetText(string.Empty);
		if (m_InputValueLabel)
			m_InputValueLabel.SetText(string.Empty);
	}

	private string SanitizeCodeText(string raw)
	{
		string result = string.Empty;
		for (int i = 0; i < raw.Length(); i++)
		{
			string ch = raw.Substring(i, 1);
			if (ch >= "0" && ch <= "9")
			{
				result += ch;
				if (result.Length() >= 2)
					break;
			}
		}
		return result;
	}

	private void UpdateCodeDisplay()
	{
		if (!m_CodeDisplay)
			return;

		string raw = m_CodeDisplay.GetText();
		string cleaned = SanitizeCodeText(raw);
		if (cleaned != raw)
			m_CodeDisplay.SetText(cleaned);
		if (m_InputValueLabel)
			m_InputValueLabel.SetText(cleaned);
		m_CodeValue = cleaned;
		m_CodeDisplay.Show(true);
	}

	private void EnforceInputLimitTick()
	{
		UpdateCodeDisplay();
	}

	private void TryConfirmCode()
	{
		if (m_Joining)
			return;

		string answer = GetCodeText();
		if (answer == string.Empty)
		{
			ShowEmptyInputMessage();
			return;
		}

		SubmitCode(answer.ToInt());
	}

	private void SubmitCode(int answer)
	{
		if (g_Game.m_JoinScreenPassed)
			return;

		if (answer == m_ExpectedCode)
			OnCodeAccepted();
		else
			OnCodeRejected();
	}

	private void OnCodeAccepted()
	{
		ShowJoiningState();
		g_Game.OnJoinScreenPassed();
	}

	private void ShowJoiningState()
	{
		m_Joining = true;
		m_ConfirmHovered = false;
		m_QuitHovered = false;
		m_HoveredKey = null;
		GetGame().GetCallQueue(CALL_CATEGORY_GUI).Remove(EnforceInputLimitTick);
		ClearInputFocus();
		HideFailMessage();
		g_Game.ClearJoinHudDigits();
		HideQuitConfirm();

		if (m_CaptchaCard)
			m_CaptchaCard.Show(false);

		if (m_ConfirmButton)
		{
			m_ConfirmButton.SetFlags(WidgetFlags.DISABLED);
			m_ConfirmButton.Show(false);
		}

		if (m_JoiningBar)
			m_JoiningBar.Show(true);
	}

	private void OnCodeRejected()
	{
		SetTriesLeft(g_Game.m_JoinScreenTries - 1);
		if (g_Game.m_JoinScreenTries > 0)
		{
			ClearCodeInput();
			UpdateCodeDisplay();
			ClearInputFocus();
			m_ExpectedCode = Math.RandomInt(0, 100);
			UpdateChallengeDigits(m_ExpectedCode);
			ShowFailMessage();
		}
		else
		{
			FailOut();
		}
	}

	private void ShowEmptyInputMessage()
	{
		if (!m_FailLabel)
			return;

		HideQuitConfirm();
		m_FailLabel.SetText("Type the two numbers first.");
		m_FailLabel.Show(true);
	}

	// The tries count lives in the header, so the message only says what happened.
	private void ShowFailMessage()
	{
		if (!m_FailLabel)
			return;

		HideQuitConfirm();
		m_FailLabel.SetText("Wrong code. Here are new numbers.");
		m_FailLabel.Show(true);
	}

	private void HideFailMessage()
	{
		if (m_FailLabel)
			m_FailLabel.Show(false);
	}

	// Shares the message row with FailLabel, so only one shows at a time.
	private void ShowQuitConfirm()
	{
		HideFailMessage();

		if (m_QuitWarningLabel)
		{
			m_QuitWarningLabel.SetText(CAPTCHA_EXIT_WARNING);
			m_QuitWarningLabel.Show(true);
		}

		if (m_QuitConfirmButton)
			m_QuitConfirmButton.Show(true);
	}

	private void HideQuitConfirm()
	{
		m_QuitConfirmHovered = false;

		if (m_QuitWarningLabel)
			m_QuitWarningLabel.Show(false);

		if (m_QuitConfirmButton)
			m_QuitConfirmButton.Show(false);

		ApplyButtonColors();
	}

	private void CancelJoin()
	{
		ExitJoinScreen();
	}

	private void FailOut()
	{
		ExitJoinScreen();
	}

	private void ExitJoinScreen()
	{
		g_Game.m_JoinPendingConnect = false;
		g_Game.m_JoinScreenPassed = false;
		g_Game.m_JoinScreenTries = 3;
		g_Game.RequestExit(0);
	}

	void BeginRound()
	{
		m_Joining = false;
		ClearCodeInput();
		m_InputFocused = false;
		m_QuitHovered = false;
		m_ConfirmHovered = false;
		m_QuitConfirmHovered = false;
		m_HoveredKey = null;

		if (m_CaptchaCard)
			m_CaptchaCard.Show(true);

		if (m_QuitButton)
		{
			m_QuitButton.ClearFlags(WidgetFlags.DISABLED);
			m_QuitButton.Show(true);
		}

		if (m_ConfirmButton)
		{
			m_ConfirmButton.ClearFlags(WidgetFlags.DISABLED);
			m_ConfirmButton.Show(true);
		}

		if (m_JoiningBar)
			m_JoiningBar.Show(false);

		ApplyInputColors();
		ApplyButtonColors();
		UpdateCodeDisplay();
		HideFailMessage();
		HideQuitConfirm();
		m_ExpectedCode = Math.RandomInt(0, 100);
		UpdateChallengeDigits(m_ExpectedCode);
		SetInputFocus();
	}

	private void UpdateChallengeDigits(int code)
	{
		m_ExpectedCode = code;
		g_Game.RequestJoinHudDigits(code);
	}

	void SetTriesLeft(int tries)
	{
		g_Game.m_JoinScreenTries = tries;
		UpdateTriesLabel();
	}

	private void UpdateTriesLabel()
	{
		if (!m_TriesLabel)
			return;

		int tries = g_Game.m_JoinScreenTries;
		if (tries == 1)
		{
			m_TriesLabel.SetText("1 try left");
			m_TriesLabel.SetColor(COLOR_ERROR);
		}
		else
		{
			m_TriesLabel.SetText(string.Format("%1 tries left", tries));
			m_TriesLabel.SetColor(COLOR_MUTED);
		}
	}
}
