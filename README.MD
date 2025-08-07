# GenericTwinCesiumPlugin
The GenericTwinCesiumPlugin enhances the Generic Twin framework by providing additional layers that integrate rich Cesium content. This allows for advanced 3D visualization and interaction within your Generic Twin applications.

## Cesium for Unreal
To utilize Cesium functionality within your project, the official Cesium for Unreal plugin must be enabled. You can acquire this plugin from two primary sources:
- **Unreal Engine Marketplace:** https://www.unrealengine.com/marketplace/en-US/product/cesium-for-unreal
- **GitHub Repository:** https://github.com/CesiumGS/cesium-unreal


## How to use it

The GenericTwinCesiumPlugin currently provides a Cesium 3D tile set layer, allowing you to integrate high-fidelity 3D geospatial content. You can add as many of these layers as your project requires.

For each Cesium 3D tile set layer, you must specify its Cesium Ion Asset ID. This ID links to your specific dataset hosted on Cesium Ion.

Additionally, you can include overlays to enhance your tile sets, such as raster imagery. It's also highly recommended to provide a custom name for each layer; this helps in easily distinguishing and managing them within the layer manager.

Example: Standard Cesium Terrain with Bing Aerial Map Overlay

Here's an example configuration for adding standard Cesium world terrain and overlaying it with a Bing Maps Aerial imagery:

```
{	"type": "Cesium3DTileset"
,	"custom_name": "Cesium World Terrain"
,	"parameters":	{	"asset_id": 1
					,	"overlays": [{"type": "raster", "asset_id": 2}]
					}
}
```

And here is another example adding standard Cesium OSM building layer:
```
{	"type": "Cesium3DTileset"
,	"custom_name": "Cesium OSM Buildings"
,	"parameters":	{	"asset_id": 96188
					}
}
```
