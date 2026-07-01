#include <fltKernel.h>
#include <dontuse.h>
#include <suppress.h>

PFLT_FILTER gFilter = NULL;

// Função auxiliar

BOOLEAN
IsMonitoredDirectory(
	PUNICODE_STRING FileName
)
{
	if (FileName == NULL ||
		FileName->Buffer == NULL)
	{
		return FALSE;
	}

	return wcsstr(
		FileName->Buffer,
		L"\\pasta_monitorada\\"
	) != NULL;
}

// Callbacks IRP_MJ_CREATE

FLT_PREOP_CALLBACK_STATUS
PreCreate(
	PFLT_CALLBACK_DATA Data,
	PCFLT_RELATED_OBJECTS FltObjects,
	PVOID* CompletionContext
)
{
	UNREFERENCED_PARAMETER(FltObjects);
	UNREFERENCED_PARAMETER(CompletionContext);

	PFLT_FILE_NAME_INFORMATION NameInfo;
	NTSTATUS status;

	status = FltGetFileNameInformation(
		Data,
		FLT_FILE_NAME_NORMALIZED |
		FLT_FILE_NAME_QUERY_DEFAULT,
		&NameInfo
	);

	if (NT_SUCCESS(status))
	{
		if (NT_SUCCESS(
			FltParseFileNameInformation(NameInfo)))
		{
			if (IsMonitoredDirectory(&NameInfo->Name))
			{
				FltReleaseFileNameInformation(NameInfo);

				return FLT_PREOP_SUCCESS_WITH_CALLBACK;
			}
		}

		FltReleaseFileNameInformation(NameInfo);
	}

	return FLT_PREOP_SUCCESS_NO_CALLBACK;
}


FLT_POSTOP_CALLBACK_STATUS
PostCreate(
	PFLT_CALLBACK_DATA Data,
	PCFLT_RELATED_OBJECTS FltObjects,
	PVOID CompletionContext,
	FLT_POST_OPERATION_FLAGS Flags
)
{
	UNREFERENCED_PARAMETER(FltObjects);
	UNREFERENCED_PARAMETER(CompletionContext);
	UNREFERENCED_PARAMETER(Flags);
	PFLT_FILE_NAME_INFORMATION NameInfo;

	if (NT_SUCCESS(Data->IoStatus.Status))
	{
		if (Data->IoStatus.Information == FILE_CREATED) {
			if (NT_SUCCESS(
				FltGetFileNameInformation(
					Data,
					FLT_FILE_NAME_NORMALIZED |
					FLT_FILE_NAME_QUERY_DEFAULT,
					&NameInfo
				)))
			{
				if (NT_SUCCESS(
					FltParseFileNameInformation(NameInfo)))
				{
					if (IsMonitoredDirectory(&NameInfo->Name)) {
						DbgPrint(
							"Arquivo criado: %wZ\n",
							&NameInfo->Name
						);

					}
				}

				FltReleaseFileNameInformation(NameInfo);
			}

		}


	}

	return FLT_POSTOP_FINISHED_PROCESSING;
}

// Callbacks IRP_MJ_WRITE

FLT_PREOP_CALLBACK_STATUS
PreWrite(
	PFLT_CALLBACK_DATA Data,
	PCFLT_RELATED_OBJECTS FltObjects,
	PVOID* CompletionContext
)
{
	UNREFERENCED_PARAMETER(FltObjects);
	UNREFERENCED_PARAMETER(CompletionContext);

	PFLT_FILE_NAME_INFORMATION NameInfo;

	if (Data->Iopb->Parameters.Write.Length == 0)
	{
		return FLT_PREOP_SUCCESS_NO_CALLBACK;
	}

	if (NT_SUCCESS(
		FltGetFileNameInformation(
			Data,
			FLT_FILE_NAME_NORMALIZED |
			FLT_FILE_NAME_QUERY_DEFAULT,
			&NameInfo)))
	{


		if (NT_SUCCESS(
			FltParseFileNameInformation(NameInfo)))
		{
			if (IsMonitoredDirectory(&NameInfo->Name)) {
				
				FltReleaseFileNameInformation(NameInfo);

				return FLT_PREOP_SUCCESS_WITH_CALLBACK;

			}
		}

		FltReleaseFileNameInformation(NameInfo);
	}

	return FLT_PREOP_SUCCESS_NO_CALLBACK;
}

FLT_POSTOP_CALLBACK_STATUS
PostWrite(
	PFLT_CALLBACK_DATA Data,
	PCFLT_RELATED_OBJECTS FltObjects,
	PVOID CompletionContext,
	FLT_POST_OPERATION_FLAGS Flags
)
{
	UNREFERENCED_PARAMETER(FltObjects);
	UNREFERENCED_PARAMETER(CompletionContext);
	UNREFERENCED_PARAMETER(Flags);

	PFLT_FILE_NAME_INFORMATION NameInfo;

	if (!NT_SUCCESS(Data->IoStatus.Status))
	{
		return FLT_POSTOP_FINISHED_PROCESSING;
	}

	if (NT_SUCCESS(
		FltGetFileNameInformation(
			Data,
			FLT_FILE_NAME_NORMALIZED |
			FLT_FILE_NAME_QUERY_DEFAULT,
			&NameInfo)))
	{
		if (NT_SUCCESS(
			FltParseFileNameInformation(NameInfo)))
		{
			if (IsMonitoredDirectory(&NameInfo->Name)) {
				DbgPrint(
					"Arquivo modificado: %wZ\n",
					&NameInfo->Name
				);

			}
		}

		FltReleaseFileNameInformation(NameInfo);
	}

	return FLT_POSTOP_FINISHED_PROCESSING;
}

// Callbacks IRP_MJ_SET_INFORMATION

FLT_PREOP_CALLBACK_STATUS
PreSetInformation(
	PFLT_CALLBACK_DATA Data,
	PCFLT_RELATED_OBJECTS FltObjects,
	PVOID* CompletionContext
)
{
	UNREFERENCED_PARAMETER(FltObjects);
	UNREFERENCED_PARAMETER(CompletionContext);

	FILE_INFORMATION_CLASS fic =
		Data->Iopb->Parameters.SetFileInformation.FileInformationClass;

	if (fic != FileDispositionInformation &&
		fic != FileDispositionInformationEx &&
		fic != FileRenameInformation &&
		fic != FileRenameInformationEx)
	{
		return FLT_PREOP_SUCCESS_NO_CALLBACK;
	}

	PFLT_FILE_NAME_INFORMATION NameInfo;

	if (NT_SUCCESS(
		FltGetFileNameInformation(
			Data,
			FLT_FILE_NAME_NORMALIZED |
			FLT_FILE_NAME_QUERY_DEFAULT,
			&NameInfo)))
	{
		if (NT_SUCCESS(
			FltParseFileNameInformation(NameInfo)))
		{
			if (IsMonitoredDirectory(&NameInfo->Name))
			{
				FltReleaseFileNameInformation(NameInfo);

				return FLT_PREOP_SUCCESS_WITH_CALLBACK;
			}
		}

		FltReleaseFileNameInformation(NameInfo);
	}

	return FLT_PREOP_SUCCESS_NO_CALLBACK;
}

FLT_POSTOP_CALLBACK_STATUS
PostSetInformation(
	PFLT_CALLBACK_DATA Data,
	PCFLT_RELATED_OBJECTS FltObjects,
	PVOID CompletionContext,
	FLT_POST_OPERATION_FLAGS Flags
)
{
	UNREFERENCED_PARAMETER(FltObjects);
	UNREFERENCED_PARAMETER(CompletionContext);
	UNREFERENCED_PARAMETER(Flags);

	PFLT_FILE_NAME_INFORMATION NameInfo;

	if (!NT_SUCCESS(Data->IoStatus.Status))
	{
		return FLT_POSTOP_FINISHED_PROCESSING;
	}

	if (!NT_SUCCESS(
		FltGetFileNameInformation(
			Data,
			FLT_FILE_NAME_NORMALIZED |
			FLT_FILE_NAME_QUERY_DEFAULT,
			&NameInfo)))
	{
		return FLT_POSTOP_FINISHED_PROCESSING;
	}

	if(NT_SUCCESS(
		FltParseFileNameInformation(NameInfo)))
	{
		if (IsMonitoredDirectory(&NameInfo->Name))
		{
			FILE_INFORMATION_CLASS fic =
				Data->Iopb->Parameters.SetFileInformation.FileInformationClass;

			switch (fic)
			{
			case FileDispositionInformation:
			case FileDispositionInformationEx:

				DbgPrint(
					"Arquivo deletado: %wZ\n",
					&NameInfo->Name
				);
				break;

			case FileRenameInformation:
			case FileRenameInformationEx:

				DbgPrint(
					"Arquivo renomeado: %wZ\n",
					&NameInfo->Name
				);
				break;
			}
		}
	}

	FltReleaseFileNameInformation(NameInfo);

	return FLT_POSTOP_FINISHED_PROCESSING;
}


// Filter unload

NTSTATUS
FilterUnload(
	FLT_FILTER_UNLOAD_FLAGS Flags
)
{
	UNREFERENCED_PARAMETER(Flags);

	DbgPrint("Minifilter descarregando\n");

	FltUnregisterFilter(gFilter);

	return STATUS_SUCCESS;
}

// Registro das Callbacks para o filtro

CONST FLT_OPERATION_REGISTRATION Callbacks[] =
{
	{
		IRP_MJ_CREATE,
		0,
		PreCreate,
		PostCreate
	},

	{
		IRP_MJ_WRITE,
		0,
		PreWrite,
		PostWrite
	},

	{
		IRP_MJ_SET_INFORMATION,
		0,
		PreSetInformation,
		PostSetInformation
	},

	{ IRP_MJ_OPERATION_END }
};



// Registro do filtro

CONST FLT_REGISTRATION FilterRegistration =
{
	sizeof(FLT_REGISTRATION),

	FLT_REGISTRATION_VERSION,

	0,

	NULL,

	Callbacks,

	FilterUnload,

	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL
};

extern "C" NTSTATUS
DriverEntry(
	PDRIVER_OBJECT DriverObject,
	PUNICODE_STRING RegistryPath
)
{
	NTSTATUS status;

	UNREFERENCED_PARAMETER(RegistryPath);

	status = FltRegisterFilter(
		DriverObject,
		&FilterRegistration,
		&gFilter
	);

	if (!NT_SUCCESS(status))
		return status;

	status = FltStartFiltering(gFilter);

	if (!NT_SUCCESS(status))
	{
		FltUnregisterFilter(gFilter);
		return status;
	}

	return STATUS_SUCCESS;
}

