using System;
using System.IO;

using UnityEngine;

using Object = UnityEngine.Object;

namespace TUK.Editor
{
    /**
     * @class TUKBinaryWriter
     * @brief 과제 런타임이 읽는 바이너리 데이터의 기본 값과 문자열을 기록합니다.
     */
    internal class TUKBinaryWriter : IDisposable
    {
        /**
         * @brief `Stream`.
         */
        private readonly FileStream _Stream;

        /**
         * @brief `Writer`.
         */
        private readonly BinaryWriter _Writer;

        /**
         * @brief `TUKBinaryWriter` 인스턴스의 상태를 주어진 값으로 초기화합니다.
         * @param path 경로
         */
        internal TUKBinaryWriter(string path)
        {
            string fullPath = Path.GetFullPath(path);
            Directory.CreateDirectory(Path.GetDirectoryName(fullPath));

            _Stream = new(fullPath, FileMode.Create, FileAccess.Write);
            _Writer = new(_Stream);
        }

        /**
         * @brief `Dispose`를 처리합니다.
         */
        public void Dispose()
        {
            _Writer.Dispose();

            Debug.Log($"[TUK] 파일 기록 종료: {_Stream.Name}");
        }

        /**
         * @brief 해당 내보낼 에셋의 이름을 반환합니다.
         * @param asset 에셋
         * @return 해당 내보낼 에셋의 이름
         */
        internal static string GetName(Object asset)
        {
            return string.Join("_", asset.name.Split(Path.GetInvalidFileNameChars())).Trim().TrimEnd('.');
        }

        /**
         * @brief 출력 루트를 반환합니다.
         * @param filePath 파일 경로
         * @return 출력 루트
         */
        internal static string GetOutputRoot(string filePath)
        {
            DirectoryInfo directory = new FileInfo(Path.GetFullPath(filePath)).Directory;
            while (directory != null)
            {
                if (directory.Name == "Resources")
                {
                    return directory.Parent.FullName;
                }

                directory = directory.Parent;
            }

            return Path.GetDirectoryName(Path.GetFullPath(filePath));
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(int value)
        {
            _Writer.Write(value);
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(float value)
        {
            _Writer.Write(value);
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(bool value)
        {
            _Writer.Write(value);
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(string value)
        {
            _Writer.Write(value ?? "");
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(uint value)
        {
            _Writer.Write(value);
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(Color value)
        {
            _Writer.Write(value.r);
            _Writer.Write(value.g);
            _Writer.Write(value.b);
            _Writer.Write(value.a);
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(Vector2 value)
        {
            _Writer.Write(value.x);
            _Writer.Write(value.y);
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(Vector3 value)
        {
            _Writer.Write(value.x);
            _Writer.Write(value.y);
            _Writer.Write(value.z);
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(Vector4 value)
        {
            _Writer.Write(value.x);
            _Writer.Write(value.y);
            _Writer.Write(value.z);
            _Writer.Write(value.w);
        }

        /**
         * @brief `TUKBinaryWriter`를 기록합니다.
         * @param value 값
         */
        internal void Write(Quaternion value)
        {
            _Writer.Write(value.x);
            _Writer.Write(value.y);
            _Writer.Write(value.z);
            _Writer.Write(value.w);
        }
    }
}
