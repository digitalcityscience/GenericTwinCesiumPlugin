#pragma once

#include "Layers/LayerBase.h"
#include "Layers/LayerTypes.h"

#include "Cesium3DTileSetLayer.generated.h"

class ACesium3DTileset;
class ACesiumGeoreference;
class ACesiumCreditSystem;
class UCesiumIonRasterOverlay;

UCLASS()
class UCesium3DTileSetLayer	:	public ULayerBase
{

	GENERATED_BODY()

	enum class EOverlayType : int32
	{
		Raster
	};

	struct SOverlay
	{
		EOverlayType		Type;
		int32				AssetId;
	};

public:

	static const SLayerMetaData& GetLayerMetaData();
	static ULayerBase* Create(FTwinWorldContext &TwinWorldCtx, const TSharedPtr<FJsonObject> &Parameters);

	UCesium3DTileSetLayer();
	virtual ~UCesium3DTileSetLayer();

	virtual void InitializeLayer(FTwinWorldContext &TwinWorldCtx) override;

	virtual void UpdateView(FTwinWorldContext &TwinWorldCtx, float DeltaSeconds) override;

	virtual void OnVisibilityChanged(FTwinWorldContext& TwinWorldCtx) override;

	virtual void OnEndPlay(FTwinWorldContext& TwinWorldCtx) override;

private:

	void ExtractParameters(const TSharedPtr<FJsonObject>& Parameters, FTwinWorldContext &TwinWorldCtx);

	bool createCreditSystem(FTwinWorldContext &TwinWorldCtx);
	bool createGeoReference(FTwinWorldContext &TwinWorldCtx);

	ACesiumGeoreference			*m_CesiumGeoRef = 0;

	ACesiumCreditSystem			*m_CesiumCreditSystem = 0;

	int32						m_AssetId = 0;
	TArray<SOverlay>			m_OverlayData;

	ACesium3DTileset			*m_TileSet = 0;

	UCesiumIonRasterOverlay		*m_OverlayCmp = 0;

};
