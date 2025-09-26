//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TVFSServerForm *VFSServerForm;
//---------------------------------------------------------------------------
__fastcall TVFSServerForm::TVFSServerForm(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TVFSServerForm::WMCopyData(TWMCopyData &msg)
{
	int filePathLen, fileSize, pktNum;
	Char filePath[MAX_PATH + 1];
	TMemoryStream *buffer;
	TFileStream *fileStream;


	if (msg.CopyDataStruct->dwData == 0xDEADBEEF)
	{
		buffer = new TMemoryStream;
		ZeroMemory(filePath, sizeof(filePath));
		buffer->Write(msg.CopyDataStruct->lpData, msg.CopyDataStruct->cbData);
		buffer->Seek(0, soFromBeginning);
		buffer->Read(&filePathLen, sizeof(filePathLen));
		buffer->Read(filePath, filePathLen);
		buffer->Read(&pktNum, sizeof(pktNum));
		buffer->Read(&fileSize, sizeof(fileSize));

		if (DirectoryExists(ExtractFileDir(filePath)) == true)
		{
			if (pktNum > 1)
			{
				fileStream = new TFileStream(filePath, fmOpenReadWrite | fmShareDenyWrite);
				fileStream->Seek(0, soFromEnd);
			}
			else fileStream = new TFileStream(filePath, fmCreate | fmShareDenyWrite);

			fileStream->CopyFrom(buffer, fileSize);
			delete fileStream;

			if (pktNum == 1)
			{
				mmo1->Lines->Add(filePath);
				//mmo1->Lines->Add("Size: " + IntToStr(fileSize));
				mmo1->Lines->Add("");
			}
			msg.Result = 20586;
		}
		else
		{
			mmo1->Lines->Add(filePath);
			mmo1->Lines->Add("Invalid file path!, Skipping...");
			mmo1->Lines->Add("");
			msg.Result = 9999;
		}
		delete buffer;
	}


}
//---------------------------------------------------------------------------
