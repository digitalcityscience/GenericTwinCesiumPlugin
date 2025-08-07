// Copyright Epic Games, Inc. All Rights Reserved.

#include "GenericTwinCesium.h"

#include "Cesium3DTileSetLayer.h"

#include "Layers/LayerRepository.h"


#define LOCTEXT_NAMESPACE "FGenericTwinCesiumModule"

void FGenericTwinCesiumModule::StartupModule()
{
	LayerRepository::GetInstance().RegisterLayer(UCesium3DTileSetLayer::GetLayerMetaData(), &UCesium3DTileSetLayer::Create);
}

void FGenericTwinCesiumModule::ShutdownModule()
{
}


void FGenericTwinCesiumModule::PostLoadCallback()
{
	LayerRepository::GetInstance().RegisterLayer(UCesium3DTileSetLayer::GetLayerMetaData(), &UCesium3DTileSetLayer::Create);
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FGenericTwinCesiumModule, GenericTwinCesium)
