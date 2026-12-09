#include "IDUIMail.h"
#include "IDMail.h"
#include "IDUIIcons.h"
#include "IDUIButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"

namespace
{
const FLinearColor Background(0.063f, 0.094f, 0.125f);
const FLinearColor Panel(0.102f, 0.149f, 0.188f);
const FLinearColor Text(0.922f, 0.933f, 0.941f);
const FLinearColor Muted(0.659f, 0.710f, 0.741f);
const FLinearColor Cyan(0.439f, 0.722f, 0.769f);
const FLinearColor Orange(0.965f, 0.612f, 0.161f);
}

class SIDMailScreen : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SIDMailScreen) : _Mail(nullptr) {}
        SLATE_ARGUMENT(TWeakObjectPtr<UIDMail>, Mail)
    SLATE_END_ARGS()

    void Construct(const FArguments& A)
    {
        Mail = A._Mail;
        ChildSlot
        [
            SNew(SBorder).Padding(18).BorderBackgroundColor(Background)
            [
                SNew(SVerticalBox)
                + SVerticalBox::Slot().AutoHeight()
                [
                    SNew(STextBlock).Text(FText::FromString(TEXT("HỘP THƯ")))
                    .ColorAndOpacity(Text).Font(FCoreStyle::Get().GetFontStyle("EmbossedText"))
                ]
                + SVerticalBox::Slot().FillHeight(1).Padding(0, 14)
                [
                    SNew(SHorizontalBox)
                    + SHorizontalBox::Slot().FillWidth(0.42f)
                    [
                        SNew(SBorder).Padding(8).BorderBackgroundColor(Panel)[SAssignNew(List, SVerticalBox)]
                    ]
                    + SHorizontalBox::Slot().FillWidth(0.58f).Padding(12, 0, 0, 0)
                    [
                        SNew(SBorder).Padding(16).BorderBackgroundColor(Panel)[SAssignNew(Detail, SVerticalBox)]
                    ]
                ]
            ]
        ];
        Refresh();
    }

private:
    TWeakObjectPtr<UIDMail> Mail;
    TSharedPtr<SVerticalBox> List;
    TSharedPtr<SVerticalBox> Detail;

    void Refresh()
    {
        List->ClearChildren();
        Detail->ClearChildren();
        if (!Mail.IsValid())
        {
            Detail->AddSlot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("Không thể tải hộp thư."))).ColorAndOpacity(Muted)];
            return;
        }

        const TArray<FIDMailMessage>& Messages = Mail->GetMessages();
        if (Messages.Num() == 0)
        {
            List->AddSlot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("Chưa có thư"))).ColorAndOpacity(Muted)];
            return;
        }

        for (const FIDMailMessage& Message : Messages)
        {
            const FString Id = Message.Id;
            const FString Subject = Message.Subject;
            List->AddSlot().AutoHeight().Padding(0, 0, 0, 6)
            [
                SNew(SIDUIButton).Style(EIDUIButtonStyle::Tile)
                .OnClicked(FSimpleDelegate::CreateLambda([this, Id]()
                {
                    if (Mail.IsValid())
                    {
                        Mail->MarkRead(Id);
                        Refresh();
                        Show(Id);
                    }
                }))
                [
                    SNew(SHorizontalBox)
                    + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
                    [SNew(SIDUIIcon).Kind(EIDUIIcon::Envelope).Color(Cyan)]
                    + SHorizontalBox::Slot().FillWidth(1).Padding(8, 0)
                    [SNew(STextBlock).Text(FText::FromString(Subject)).ColorAndOpacity(Text)]
                    + SHorizontalBox::Slot().AutoWidth()
                    [SNew(STextBlock).Text(FText::FromString(Message.bRead ? TEXT("") : TEXT("•"))).ColorAndOpacity(Orange)]
                ]
            ];
        }
        Show(Messages[0].Id);
    }

    void Show(const FString& Id)
    {
        Detail->ClearChildren();
        if (!Mail.IsValid())
        {
            Detail->AddSlot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("Không thể tải hộp thư."))).ColorAndOpacity(Muted)];
            return;
        }

        const FIDMailMessage* Found = nullptr;
        for (const FIDMailMessage& Message : Mail->GetMessages())
        {
            if (Message.Id == Id)
            {
                Found = &Message;
                break;
            }
        }
        if (!Found)
        {
            Detail->AddSlot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(TEXT("Không tìm thấy thư."))).ColorAndOpacity(Muted)];
            return;
        }

        Detail->AddSlot().AutoHeight()[SNew(STextBlock).Text(FText::FromString(Found->Subject)).ColorAndOpacity(Text)];
        Detail->AddSlot().AutoHeight().Padding(0, 10)
        [SNew(STextBlock).Text(FText::FromString(Found->Body)).ColorAndOpacity(Muted).AutoWrapText(true)];
        if (Found->Credits > 0 && !Found->bClaimed)
        {
            const FString ClaimId = Found->Id;
            Detail->AddSlot().AutoHeight().Padding(0, 16)
            [
                SNew(SIDUIButton).Label(FText::FromString(TEXT("NHẬN THƯỞNG"))).Primary(true)
                .OnClicked(FSimpleDelegate::CreateLambda([this, ClaimId]()
                {
                    if (Mail.IsValid())
                    {
                        Mail->Claim(ClaimId);
                        Refresh();
                    }
                }))
            ];
        }
    }
};

TSharedRef<SWidget> IDMakeMailScreen(TWeakObjectPtr<UIDMail> Mail)
{
    return SNew(SIDMailScreen).Mail(Mail);
}
