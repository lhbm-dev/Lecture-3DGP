using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;

using UnityEditor;
using UnityEngine;

namespace TUK.Editor
{
    /**
     * @struct ModelData
     * @brief 모델 데이터를 내보낼 때 사용할 데이터 형식을 정의합니다.
     */
    internal struct ModelData
    {
        /**
         * @brief 이름.
         */
        internal string Name;

        /**
         * @brief 로컬 위치.
         */
        internal Vector3 LocalPosition;

        /**
         * @brief 로컬 회전.
         */
        internal Quaternion LocalRotation;

        /**
         * @brief 로컬 스케일.
         */
        internal Vector3 LocalScale;

        /**
         * @brief 메쉬 경로.
         */
        internal string MeshPath;

        /**
         * @brief 머터리얼 경로.
         */
        internal string MaterialPath;

        /**
         * @brief 자식 개수.
         */
        internal int ChildCount;

        /**
         * @brief 자식 목록.
         */
        internal List<ModelData> Children;
    }

    /**
     * @class TUKModelExporter
     * @brief 유니티의 모델 데이터를 과제 런타임 형식으로 저장합니다.
     */
    internal static class TUKModelExporter
    {
        /**
         * @brief 디렉터리 경로.
         */
        internal static readonly string DirectoryPath = "Resources/Models/";

        /**
         * @brief 파일 확장자.
         */
        internal static readonly string FileExtension = ".tukmodel";

        /**
         * @brief `TUKModelExporter`를 저장합니다.
         * @param writer `writer`
         * @param data 데이터
         */
        internal static void Save(TUKBinaryWriter writer, ModelData data)
        {
            writer.Write(data.Name);
            writer.Write(data.LocalPosition);
            writer.Write(data.LocalRotation);
            writer.Write(data.LocalScale);
            writer.Write(data.MeshPath);
            writer.Write(data.MaterialPath);
            writer.Write(data.Children.Count);

            foreach (ModelData child in data.Children)
            {
                Save(writer, child);
            }
        }

        /**
         * @brief 메타데이터를 반환합니다.
         * @param current 현재 값
         * @return 메타데이터
         */
        internal static ModelData GetMetaData(Transform current)
        {
            return GetMetaData(current, Environment.CurrentDirectory);
        }

        /**
         * @brief 메타데이터를 반환합니다.
         * @param current 현재 값
         * @param outputRoot 출력 루트
         * @return 메타데이터
         */
        internal static ModelData GetMetaData(Transform current, string outputRoot)
        {
            return GetMetaData(current, outputRoot, "Shaders/Standard.vert.cso", "", "", "", "Shaders/Standard.frag.cso");
        }

        /**
         * @brief 메타데이터를 반환합니다.
         * @param current 현재 값
         * @param outputRoot 출력 루트
         * @param vertexShader 정점 셰이더
         * @param hullShader 헐 셰이더
         * @param domainShader 도메인 셰이더
         * @param geometryShader 지오메트리 셰이더
         * @param pixelShader 픽셀 셰이더
         * @return 메타데이터
         */
        internal static ModelData GetMetaData(
            Transform current, string outputRoot,
            string vertexShader, string hullShader, string domainShader, string geometryShader, string pixelShader)
        {
            return GetMetaData(current, outputRoot, vertexShader, hullShader, domainShader, geometryShader, pixelShader, TUKBinaryWriter.GetName(current.gameObject));
        }

        /**
         * @brief 메타데이터를 반환합니다.
         * @param current 현재 값
         * @param outputRoot 출력 루트
         * @param vertexShader 정점 셰이더
         * @param hullShader 헐 셰이더
         * @param domainShader 도메인 셰이더
         * @param geometryShader 지오메트리 셰이더
         * @param pixelShader 픽셀 셰이더
         * @param modelName 모델 이름
         * @return 메타데이터
         */
        private static ModelData GetMetaData(
            Transform current, string outputRoot,
            string vertexShader, string hullShader, string domainShader, string geometryShader, string pixelShader,
            string modelName)
        {
            string meshPath = "";
            string materialPath = "";
            List<ModelData> children = new();

            if (current.TryGetComponent(out MeshFilter meshFilter))
            {
                Mesh mesh = meshFilter.sharedMesh;
                meshPath = TUKMeshExporter.GetRelativePath(mesh, modelName);
                TUKMeshExporter.Save(Path.Combine(outputRoot, meshPath), TUKMeshExporter.GetMetaData(mesh));
            }

            if (current.TryGetComponent(out Renderer renderer))
            {
                materialPath = TUKMaterialExporter.DirectoryPath + TUKBinaryWriter.GetName(renderer.sharedMaterial) + TUKMaterialExporter.FileExtension;
                TUKMaterialExporter.Save(Path.Combine(outputRoot, materialPath), TUKMaterialExporter.GetMetaData(renderer.sharedMaterial, vertexShader, hullShader, domainShader, geometryShader, pixelShader));
            }

            if (current.childCount > 0)
            {
                foreach (Transform child in current)
                {
                    children.Add(GetMetaData(child, outputRoot, vertexShader, hullShader, domainShader, geometryShader, pixelShader, modelName));
                }
            }

            ModelData modelData = new();

            modelData.Name = current.name;

            modelData.LocalPosition = current.localPosition;
            modelData.LocalRotation = current.localRotation;
            modelData.LocalScale = current.localScale;

            modelData.MeshPath = meshPath;
            modelData.MaterialPath = materialPath;

            modelData.ChildCount = children.Count;
            modelData.Children = children;

            return modelData;
        }
    }
}
