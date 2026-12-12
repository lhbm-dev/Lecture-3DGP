using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;

using UnityEditor;
using UnityEngine;

using PackageInfo = UnityEditor.PackageManager.PackageInfo;

namespace TUK.Editor
{
    /**
     * @struct MaterialData
     * @brief 머터리얼 데이터를 내보낼 때 사용할 데이터 형식을 정의합니다.
     */
    internal struct MaterialData
    {
        /**
         * @brief 기본 색상.
         */
        internal Color BaseColor;

        /**
         * @brief 발광 색상.
         */
        internal Color EmissiveColor;

        /**
         * @brief 금속성.
         */
        internal float Metallic;

        /**
         * @brief 거칠기.
         */
        internal float Roughness;

        /**
         * @brief 기본 색상 텍스처.
         */
        internal string BaseColorTexture;

        /**
         * @brief 법선 텍스처.
         */
        internal string NormalTexture;

        /**
         * @brief 금속성 텍스처.
         */
        internal string MetallicTexture;

        /**
         * @brief 거칠기 텍스처.
         */
        internal string RoughnessTexture;

        /**
         * @brief occlusion 텍스처.
         */
        internal string OcclusionTexture;

        /**
         * @brief 발광 텍스처.
         */
        internal string EmissiveTexture;

        /**
         * @brief 높이 텍스처.
         */
        internal string HeightTexture;

        /**
         * @brief 정반사 텍스처.
         */
        internal string SpecularTexture;

        /**
         * @brief 마스크 텍스처.
         */
        internal string MaskTexture;

        /**
         * @brief 정점 셰이더.
         */
        internal string VertexShader;

        /**
         * @brief 헐 셰이더.
         */
        internal string HullShader;

        /**
         * @brief 도메인 셰이더.
         */
        internal string DomainShader;

        /**
         * @brief 지오메트리 셰이더.
         */
        internal string GeometryShader;

        /**
         * @brief 픽셀 셰이더.
         */
        internal string PixelShader;

        /**
         * @brief 텍스처 sources.
         */
        internal Dictionary<string, string> TextureSources;
    }

    /**
     * @class TUKMaterialExporter
     * @brief 유니티의 머터리얼 데이터를 과제 런타임 형식으로 저장합니다.
     */
    internal static class TUKMaterialExporter
    {
        /**
         * @brief 디렉터리 경로.
         */
        internal static readonly string DirectoryPath = "Resources/Materials/";

        /**
         * @brief 파일 확장자.
         */
        internal static readonly string FileExtension = ".tukmat";

        /**
         * @brief `AvailableExtensions`.
         */
        private static readonly string[] AvailableExtensions =
        {
            ".png",
            ".jpg",
            ".jpeg",
            ".tga",
            ".tif",
            ".tiff",
            ".psd",
            ".exr",
            ".hdr",
            ".bmp",
            ".dds"
        };

        /**
         * @brief `TUKMaterialExporter`를 저장합니다.
         * @param path 경로
         * @param data 데이터
         */
        internal static void Save(string path, MaterialData data)
        {
            SaveTextures(TUKBinaryWriter.GetOutputRoot(path), data);
            using (TUKBinaryWriter writer = new(path))
            {
                Save(writer, data);
            }
        }

        /**
         * @brief `Textures`를 저장합니다.
         * @param root 루트
         * @param data 데이터
         */
        internal static void SaveTextures(string root, MaterialData data)
        {
            foreach (var texture in data.TextureSources)
            {
                string destination = Path.GetFullPath(Path.Combine(root, texture.Key));
                Directory.CreateDirectory(Path.GetDirectoryName(destination));

                if (!string.Equals(destination, texture.Value, StringComparison.OrdinalIgnoreCase))
                {
                    File.Copy(texture.Value, destination, true);
                }
            }
        }

        /**
         * @brief `TUKMaterialExporter`를 저장합니다.
         * @param writer `writer`
         * @param data 데이터
         */
        internal static void Save(TUKBinaryWriter writer, MaterialData data)
        {
            writer.Write(data.BaseColor);
            writer.Write(data.EmissiveColor);
            writer.Write(data.Metallic);
            writer.Write(data.Roughness);

            writer.Write(data.BaseColorTexture);
            writer.Write(data.NormalTexture);
            writer.Write(data.MetallicTexture);
            writer.Write(data.RoughnessTexture);
            writer.Write(data.OcclusionTexture);
            writer.Write(data.EmissiveTexture);
            writer.Write(data.HeightTexture);
            writer.Write(data.SpecularTexture);
            writer.Write(data.MaskTexture);

            writer.Write(data.VertexShader);
            writer.Write(data.HullShader);
            writer.Write(data.DomainShader);
            writer.Write(data.GeometryShader);
            writer.Write(data.PixelShader);
        }

        /**
         * @brief 텍스처를 반환합니다.
         * @param material 머터리얼
         * @param sources `sources`
         * @return 텍스처
         */
        private static string GetTexture(Material material, Dictionary<string, string> sources, params string[] properties)
        {
            foreach (string property in properties)
            {
                if (!material.HasProperty(property))
                {
                    continue;
                }

                Texture texture = material.GetTexture(property);
                if (!texture)
                {
                    continue;
                }

                string assetPath = AssetDatabase.GetAssetPath(texture);
                if (!(texture is Texture2D) || string.IsNullOrEmpty(assetPath))
                {
                    throw new InvalidOperationException($"{material.name}: {property} 속성에는 외부 이미지 Texture2D가 필요합니다.");
                }

                var package = PackageInfo.FindForAssetPath(assetPath);
                string source = package == null ? Path.GetFullPath(assetPath) :
                Path.Combine(package.resolvedPath, assetPath.Substring(package.assetPath.Length).TrimStart('/'));

                string extension = Path.GetExtension(source).ToLowerInvariant();
                if (!AvailableExtensions.Contains(extension) || !File.Exists(source))
                {
                    throw new InvalidOperationException($"원본 텍스처 이미지가 필요합니다: {assetPath}");
                }

                string normalizedAssetPath = assetPath.Replace('\\', '/');
                int texturesIndex = normalizedAssetPath.LastIndexOf("/Textures/", StringComparison.OrdinalIgnoreCase);
                string textureDirectory = "";

                if (texturesIndex >= 0)
                {
                    string texturePath = normalizedAssetPath.Substring(texturesIndex + "/Textures/".Length);
                    textureDirectory = Path.GetDirectoryName(texturePath)?.Replace('\\', '/') ?? "";
                }

                if (string.IsNullOrEmpty(textureDirectory))
                {
                    textureDirectory = TUKBinaryWriter.GetName(material);
                }

                string fileName = TUKBinaryWriter.GetName(texture) + extension;
                string relative = $"Resources/Textures/{textureDirectory}/{fileName}";
                sources[relative] = source;

                return relative;
            }

            return "";
        }

        /**
         * @brief 메타데이터를 반환합니다.
         * @param current 현재 값
         * @return 메타데이터
         */
        internal static MaterialData GetMetaData(Material current)
        {
            return GetMetaData(current, "Shaders/Standard.vert.cso", "", "", "", "Shaders/Standard.frag.cso");
        }

        /**
         * @brief 메타데이터를 반환합니다.
         * @param current 현재 값
         * @param vertexShader 정점 셰이더
         * @param hullShader 헐 셰이더
         * @param domainShader 도메인 셰이더
         * @param geometryShader 지오메트리 셰이더
         * @param pixelShader 픽셀 셰이더
         * @return 메타데이터
         */
        internal static MaterialData GetMetaData(
            Material current,
            string vertexShader, string hullShader, string domainShader, string geometryShader, string pixelShader)
        {
            Color baseColor = Color.white;
            Color emissiveColor = Color.black;
            float metallic = 0f;
            float roughness = 0.5f;

            Dictionary<string, string> sources = new();

            if (current.HasProperty("_BaseColor"))
            {
                baseColor = current.GetColor("_BaseColor");
            }
            else if (current.HasProperty("_Color"))
            {
                baseColor = current.GetColor("_Color");
            }
            if (current.HasProperty("_EmissionColor"))
            {
                emissiveColor = current.GetColor("_EmissionColor");
            }

            if (current.HasProperty("_Metallic"))
            {
                metallic = Mathf.Clamp01(current.GetFloat("_Metallic"));
            }

            if (current.HasProperty("_Roughness"))
            {
                roughness = Mathf.Clamp01(current.GetFloat("_Roughness"));
            }
            else if (current.HasProperty("_Smoothness"))
            {
                roughness = 1f - Mathf.Clamp01(current.GetFloat("_Smoothness"));
            }
            else if (current.HasProperty("_Glossiness"))
            {
                roughness = 1f - Mathf.Clamp01(current.GetFloat("_Glossiness"));
            }

            MaterialData materialData = new();

            materialData.BaseColor = baseColor;
            materialData.EmissiveColor = emissiveColor;

            materialData.Metallic = metallic;
            materialData.Roughness = roughness;

            materialData.BaseColorTexture = GetTexture(current, sources, "_BaseMap", "_BaseColorMap", "_MainTex");
            materialData.NormalTexture = GetTexture(current, sources, "_BumpMap", "_NormalMap");
            materialData.MetallicTexture = GetTexture(current, sources, "_MetallicGlossMap", "_MetallicMap");
            materialData.RoughnessTexture = GetTexture(current, sources, "_RoughnessMap");
            materialData.OcclusionTexture = GetTexture(current, sources, "_OcclusionMap", "_AmbientOcclusionMap");
            materialData.EmissiveTexture = GetTexture(current, sources, "_EmissionMap", "_EmissiveColorMap");
            materialData.HeightTexture = GetTexture(current, sources, "_ParallaxMap", "_HeightMap");
            materialData.SpecularTexture = GetTexture(current, sources, "_SpecGlossMap", "_SpecularColorMap");
            materialData.MaskTexture = GetTexture(current, sources, "_MaskMap");

            materialData.VertexShader = vertexShader;
            materialData.HullShader = hullShader;
            materialData.DomainShader = domainShader;
            materialData.GeometryShader = geometryShader;
            materialData.PixelShader = pixelShader;

            materialData.TextureSources = sources;

            return materialData;
        }
    }
}
