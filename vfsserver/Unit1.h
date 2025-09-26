//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
//---------------------------------------------------------------------------
class TVFSServerForm : public TForm
{
__published:	// IDE-managed Components
	TMemo *mmo1;
	void __fastcall WMCopyData(TWMCopyData &msg);
private:	// User declarations
public:		// User declarations
	__fastcall TVFSServerForm(TComponent* Owner);
	BEGIN_MESSAGE_MAP
		MESSAGE_HANDLER(WM_COPYDATA, TWMCopyData, WMCopyData)
	END_MESSAGE_MAP(TForm)
};
//---------------------------------------------------------------------------
extern PACKAGE TVFSServerForm *VFSServerForm;
//---------------------------------------------------------------------------
#endif
