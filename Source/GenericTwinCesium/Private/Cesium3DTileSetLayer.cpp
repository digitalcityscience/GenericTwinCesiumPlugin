
#include "Cesium3DTileSetLayer.h"

#include "TwinWorldContext.h"

#include "Common/Configuration/JsonParser.h"

#include "CesiumCreditSystem.h"
#include "Cesium3DTileset.h"
#include "CesiumGeoreference.h"
#include "CesiumIonRasterOverlay.h"

#include "GeoReferencingSystem.h"
#include "Kismet/GameplayStatics.h"


const SLayerMetaData& UCesium3DTileSetLayer::GetLayerMetaData()
{
	static SLayerMetaData layerMetaData =	{	TEXT("Cesium3DTileSet")
											,	FText::FromString(TEXT("Cesium 3D Tile Set"))
											,	FText::FromString(TEXT("Layer for providing 3D Cesium tile set content"))
											,	ELayerContributionType::Visualisation
											,	ELayerCreationType::RuntimeMultiple
											};

	return layerMetaData;
}

ULayerBase* UCesium3DTileSetLayer::Create(FTwinWorldContext &TwinWorldCtx, const TSharedPtr<FJsonObject> &Parameters)
{
	UCesium3DTileSetLayer *layer = NewObject<UCesium3DTileSetLayer>(TwinWorldCtx.World, FName(), RF_Standalone);

	if(layer)
	{
		layer->OnConstruction(GetLayerMetaData(), ELayerPriority::Medium);
		layer->ExtractParameters(Parameters, TwinWorldCtx);
	}

	return layer;
}



UCesium3DTileSetLayer::UCesium3DTileSetLayer()
{
}

UCesium3DTileSetLayer::~UCesium3DTileSetLayer()
{
}

void UCesium3DTileSetLayer::ExtractParameters(const TSharedPtr<FJsonObject>& Parameters, FTwinWorldContext &TwinWorldCtx)
{
	GenericTwin::FJsonParser parser(Parameters);

	TMap<FString, uint32> overlayTypeMap =	{	{TEXT("raster"), static_cast<uint32> (EOverlayType::Raster)}
											};

	if	(parser.Parse	(	{	{GenericTwin::EJsonDataType::Integer, TEXT("asset_id"), &m_AssetId}
						}
					)
		)
	{
		const int32 numOverlays = parser.PushArray(TEXT("overlays"));
		if(numOverlays > 0)
		{
			for(int32 i = 0; i < numOverlays; ++i)
			{
				SOverlay overlayData;
				if	(	parser.ParseArrayValue	(	i
												,	{	{GenericTwin::EJsonDataType::Enumerator, TEXT("type"), &overlayData.Type, false, overlayTypeMap}
													,	{GenericTwin::EJsonDataType::Integer, TEXT("asset_id"), &overlayData.AssetId}
													}
												)
					)
				{
					m_OverlayData.Add(overlayData);
				}
			}
			parser.PopArray();
		}
	}
}

void UCesium3DTileSetLayer::InitializeLayer(FTwinWorldContext &TwinWorldCtx)
{
	if	(	m_AssetId > 0
		&&	createCreditSystem(TwinWorldCtx)
		&&	createGeoReference(TwinWorldCtx)
		)
	{
		m_TileSet = TwinWorldCtx.World->SpawnActorDeferred<ACesium3DTileset>(ACesium3DTileset::StaticClass(), FTransform(), 0, 0, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if(m_TileSet)
		{
			m_TileSet->SetGeoreference(m_CesiumGeoRef);
			m_TileSet->SetCreditSystem(m_CesiumCreditSystem);

			m_TileSet->SetIonAssetID(m_AssetId);

			for(const SOverlay &overlayData : m_OverlayData)
			{
				switch(overlayData.Type)
				{
					case EOverlayType::Raster:
						{
							UCesiumIonRasterOverlay *overlayCmp = Cast<UCesiumIonRasterOverlay>( m_TileSet->AddComponentByClass(UCesiumIonRasterOverlay::StaticClass(), false, FTransform(), false) );
							if(overlayCmp)
							{
								overlayCmp->IonAssetID = overlayData.AssetId;
							}
						}
				}
			}

			m_TileSet = Cast<ACesium3DTileset> (UGameplayStatics::FinishSpawningActor(m_TileSet, FTransform()));
		}
	}
}

void UCesium3DTileSetLayer::UpdateView(FTwinWorldContext &TwinWorldCtx, float DeltaSeconds)
{
}

void UCesium3DTileSetLayer::OnVisibilityChanged(FTwinWorldContext& TwinWorldCtx)
{
	m_TileSet->SetActorHiddenInGame(!m_isVisible);
}

void UCesium3DTileSetLayer::OnEndPlay(FTwinWorldContext &TwinWorldCtx)
{
}


bool UCesium3DTileSetLayer::createCreditSystem(FTwinWorldContext &TwinWorldCtx)
{
	m_CesiumCreditSystem = ACesiumCreditSystem::GetDefaultCreditSystem(TwinWorldCtx.World);
	return m_CesiumCreditSystem != 0;
}

bool UCesium3DTileSetLayer::createGeoReference(FTwinWorldContext &TwinWorldCtx)
{
	m_CesiumGeoRef = ACesiumGeoreference::GetDefaultGeoreference(TwinWorldCtx.World);

	if(m_CesiumGeoRef)
	{
		m_CesiumGeoRef->SetOriginLongitudeLatitudeHeight( FVector(TwinWorldCtx.GeoReferencingSystem->OriginLongitude, TwinWorldCtx.GeoReferencingSystem->OriginLatitude, TwinWorldCtx.GeoReferencingSystem->OriginAltitude) );
	}

	return m_CesiumGeoRef != 0;
}
