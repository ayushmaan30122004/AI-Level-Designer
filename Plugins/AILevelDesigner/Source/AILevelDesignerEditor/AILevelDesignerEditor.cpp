#include "AILevelDesignerEditor.h"

#include "Logging/LogMacros.h"

DEFINE_LOG_CATEGORY_STATIC(LogAILevelDesignerEditor, Log, All);

void FAILevelDesignerEditorModule::StartupModule()
{
    UE_LOG(
        LogAILevelDesignerEditor,
        Log,
        TEXT("AI Level Designer Editor module initialized.")
    );
}

void FAILevelDesignerEditorModule::ShutdownModule()
{
    UE_LOG(
        LogAILevelDesignerEditor,
        Log,
        TEXT("AI Level Designer Editor module shutting down.")
    );
}

IMPLEMENT_MODULE(
    FAILevelDesignerEditorModule,
    AILevelDesignerEditor
)