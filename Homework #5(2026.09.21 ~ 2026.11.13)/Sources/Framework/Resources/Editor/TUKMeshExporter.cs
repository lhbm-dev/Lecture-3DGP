using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;

using UnityEditor;
using UnityEngine;

namespace TUK.Editor
{
    /**
     * @struct MeshData
     * @brief 메쉬 데이터를 내보낼 때 사용할 데이터 형식을 정의합니다.
     */
    internal struct MeshData
    {
        /**
         * @brief 위치.
         */
        internal List<Vector3> Position;

        /**
         * @brief 법선.
         */
        internal List<Vector3> Normal;

        /**
         * @brief tex 좌표.
         */
        internal List<Vector2> TexCoord;

        /**
         * @brief `Indicies`.
         */
        internal List<int> Indicies;
    }

    /**
     * @class TUKMeshExporter
     * @brief 유니티의 메쉬 데이터를 과제 런타임 형식으로 저장합니다.
     */
    internal static class TUKMeshExporter
    {
        /**
         * @brief 디렉터리 경로.
         */
        internal static readonly string DirectoryPath = "Resources/Meshes/";

        /**
         * @brief 파일 확장자.
         */
        internal static readonly string FileExtension = ".tukmesh";

        /**
         * @brief relative 경로를 반환합니다.
         * @param mesh 메쉬
         * @param modelName 모델 이름
         * @return relative 경로
         */
        internal static string GetRelativePath(Mesh mesh, string modelName = null)
        {
            string meshDirectory = modelName;
            if (string.IsNullOrEmpty(meshDirectory))
            {
                string assetPath = AssetDatabase.GetAssetPath(mesh).Replace('\\', '/');
                int meshesIndex = assetPath.LastIndexOf("/Meshes/", StringComparison.OrdinalIgnoreCase);
                if (meshesIndex >= 0)
                {
                    string meshPath = assetPath.Substring(meshesIndex + "/Meshes/".Length);
                    meshDirectory = Path.GetDirectoryName(meshPath)?.Replace('\\', '/') ?? "";
                }

                if (string.IsNullOrEmpty(meshDirectory))
                {
                    meshDirectory = Path.GetFileNameWithoutExtension(assetPath);
                }
                if (string.IsNullOrEmpty(meshDirectory))
                {
                    meshDirectory = TUKBinaryWriter.GetName(mesh);
                }
            }

            return $"{DirectoryPath}{meshDirectory}/{TUKBinaryWriter.GetName(mesh)}{FileExtension}";
        }

        /**
         * @brief `TUKMeshExporter`를 저장합니다.
         * @param path 경로
         * @param data 데이터
         */
        internal static void Save(string path, MeshData data)
        {
            using (TUKBinaryWriter writer = new(path))
            {
                Save(writer, data);
            }
        }

        /**
         * @brief `TUKMeshExporter`를 저장합니다.
         * @param writer `writer`
         * @param data 데이터
         */
        internal static void Save(TUKBinaryWriter writer, MeshData data)
        {
            writer.Write(data.Position.Count);
            foreach (Vector3 value in data.Position)
            {
                writer.Write(value);
            }

            writer.Write(data.Normal.Count);
            foreach (Vector3 value in data.Normal)
            {
                writer.Write(value);
            }

            writer.Write(data.TexCoord.Count);
            foreach (Vector2 value in data.TexCoord)
            {
                writer.Write(value);
            }

            writer.Write(data.Indicies.Count);
            foreach (int value in data.Indicies)
            {
                writer.Write(value);
            }
        }

        /**
         * @brief 메타데이터를 반환합니다.
         * @param current 현재 값
         * @return 메타데이터
         */
        internal static MeshData GetMetaData(Mesh current)
        {
            if (!current.isReadable)
            {
                throw new InvalidOperationException($"{current.name}: Read/Write가 꺼져 있습니다.");
            }

            MeshData meshData = new();
            meshData.Position = new(current.vertices);
            meshData.Normal = new(current.normals);
            meshData.TexCoord = new(current.uv);
            meshData.Indicies = new(current.triangles);
            return meshData;
        }
    }
}
