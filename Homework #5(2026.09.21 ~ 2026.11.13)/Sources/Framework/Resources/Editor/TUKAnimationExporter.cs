using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;

using UnityEditor;
using UnityEngine;

namespace TUK.Editor
{
    /**
     * @struct AnimationFrameData
     * @brief 애니메이션 프레임 데이터를 내보낼 때 사용할 데이터 형식을 정의합니다.
     */
    internal struct AnimationFrameData
    {
        /**
         * @brief 시간.
         */
        internal float Time;

        /**
         * @brief 위치.
         */
        internal Vector3 Position;

        /**
         * @brief 회전.
         */
        internal Quaternion Rotation;

        /**
         * @brief 스케일.
         */
        internal Vector3 Scale;
    }

    /**
     * @struct AnimationTransformData
     * @brief 애니메이션 변환 데이터를 내보낼 때 사용할 데이터 형식을 정의합니다.
     */
    internal struct AnimationTransformData
    {
        /**
         * @brief 경로.
         */
        internal string Path;

        /**
         * @brief `Frames`.
         */
        internal List<AnimationFrameData> Frames;
    }

    /**
     * @struct AnimationData
     * @brief 애니메이션 데이터를 내보낼 때 사용할 데이터 형식을 정의합니다.
     */
    internal struct AnimationData
    {
        /**
         * @brief 이름.
         */
        internal string Name;

        /**
         * @brief `Length`.
         */
        internal float Length;

        /**
         * @brief 프레임 비율.
         */
        internal float FrameRate;

        /**
         * @brief `Transforms`.
         */
        internal List<AnimationTransformData> Transforms;
    }

    /**
     * @class TUKAnimationExporter
     * @brief 유니티의 애니메이션 데이터를 과제 런타임 형식으로 저장합니다.
     */
    internal static class TUKAnimationExporter
    {
        /**
         * @brief 디렉터리 경로.
         */
        internal static readonly string DirectoryPath = "Resources/Animations/";

        /**
         * @brief 파일 확장자.
         */
        internal static readonly string FileExtension = ".tukanim";

        /**
         * @class TransformCurves
         * @brief 변환 각 성분에 대응하는 애니메이션 곡선을 보관하는 형식을 정의합니다.
         */
        private sealed class TransformCurves
        {
            /**
             * @brief 위치.
             */
            internal readonly AnimationCurve[] Position = new AnimationCurve[3];

            /**
             * @brief 회전.
             */
            internal readonly AnimationCurve[] Rotation = new AnimationCurve[4];

            /**
             * @brief `Euler`.
             */
            internal readonly AnimationCurve[] Euler = new AnimationCurve[3];

            /**
             * @brief 스케일.
             */
            internal readonly AnimationCurve[] Scale = new AnimationCurve[3];
        }

        /**
         * @brief `TUKAnimationExporter`를 저장합니다.
         * @param path 경로
         * @param data 데이터
         */
        internal static void Save(string path, AnimationData data)
        {
            using (TUKBinaryWriter writer = new(path))
            {
                Save(writer, data);
            }
        }

        /**
         * @brief `TUKAnimationExporter`를 저장합니다.
         * @param writer `writer`
         * @param data 데이터
         */
        internal static void Save(TUKBinaryWriter writer, AnimationData data)
        {
            writer.Write(data.Name);
            writer.Write(data.Length);
            writer.Write(data.FrameRate);

            writer.Write(data.Transforms.Count);
            foreach (AnimationTransformData transform in data.Transforms)
            {
                writer.Write(transform.Path);

                writer.Write(transform.Frames.Count);
                foreach (AnimationFrameData frame in transform.Frames)
                {
                    writer.Write(frame.Time);
                    writer.Write(frame.Position);
                    writer.Write(frame.Rotation);
                    writer.Write(frame.Scale);
                }
            }
        }

        /**
         * @brief 메타데이터를 반환합니다.
         * @param current 현재 값
         * @return 메타데이터
         */
        internal static AnimationData GetMetaData(AnimationClip current)
        {
            if (!current)
            {
                return default;
            }

            string sourcePath = AssetDatabase.GetAssetPath(current);
            GameObject model = AssetDatabase.LoadAssetAtPath<GameObject>(sourcePath);

            return GetMetaData(current, model ? model.transform : null);
        }

        /**
         * @brief 메타데이터를 반환합니다.
         * @param current 현재 값
         * @param referenceRoot 참조 루트
         * @return 메타데이터
         */
        internal static AnimationData GetMetaData(AnimationClip current, Transform referenceRoot)
        {
            if (!current)
            {
                return default;
            }

            if (current.humanMotion)
            {
                Debug.LogWarning("Humanoid 클립은 Generic Transform 애니메이션으로 베이크한 뒤 내보내세요.");
                return default;
            }

            Dictionary<string, TransformCurves> curvesByPath = new(StringComparer.Ordinal);
            foreach (EditorCurveBinding binding in AnimationUtility.GetCurveBindings(current))
            {
                if (!typeof(Transform).IsAssignableFrom(binding.type))
                {
                    continue;
                }

                string property = binding.propertyName;
                int axis = "xyzw".IndexOf(property[property.Length - 1]);
                if (axis < 0)
                {
                    continue;
                }

                bool position = property.StartsWith("m_LocalPosition.", StringComparison.Ordinal) && axis < 3;
                bool rotation = property.StartsWith("m_LocalRotation.", StringComparison.Ordinal);
                bool euler = (property.StartsWith("localEulerAnglesRaw.", StringComparison.Ordinal) ||
                    property.StartsWith("localEulerAnglesBaked.", StringComparison.Ordinal) ||
                    property.StartsWith("localEulerAngles.", StringComparison.Ordinal)) && axis < 3;
                bool scale = property.StartsWith("m_LocalScale.", StringComparison.Ordinal) && axis < 3;

                if (!position && !rotation && !euler && !scale)
                {
                    continue;
                }

                if (!curvesByPath.TryGetValue(binding.path, out TransformCurves curves))
                {
                    curves = new();
                    curvesByPath.Add(binding.path, curves);
                }

                AnimationCurve curve = AnimationUtility.GetEditorCurve(current, binding);
                if (position)
                {
                    curves.Position[axis] = curve;
                }
                else if (rotation)
                {
                    curves.Rotation[axis] = curve;
                }
                else if (euler)
                {
                    curves.Euler[axis] = curve;
                }
                else
                {
                    curves.Scale[axis] = curve;
                }
            }

            if (curvesByPath.Count == 0)
            {
                Debug.LogWarning($"'{current.name}'에 내보낼 TRS 애니메이션이 없습니다.");
                return default;
            }

            AnimationData data = new();
            data.Name = current.name;
            data.Length = current.length;
            data.FrameRate = current.frameRate > 0f ? current.frameRate : 30f;
            data.Transforms = new();

            int intervals = Mathf.CeilToInt(data.Length * data.FrameRate);

            foreach (var entry in curvesByPath.OrderBy(value => value.Key, StringComparer.Ordinal))
            {
                Transform reference = referenceRoot;
                if (referenceRoot && !string.IsNullOrEmpty(entry.Key))
                {
                    reference = referenceRoot.Find(entry.Key);
                }

                Vector3 basePosition = reference ? reference.localPosition : Vector3.zero;
                Quaternion baseRotation = reference ? reference.localRotation : Quaternion.identity;
                Vector3 baseScale = reference ? reference.localScale : Vector3.one;
                TransformCurves curves = entry.Value;

                AnimationTransformData transform = new();
                transform.Path = entry.Key;
                transform.Frames = new();

                Quaternion previousRotation = baseRotation;

                for (int i = 0; i <= intervals; i++)
                {
                    float time = Mathf.Min(i / data.FrameRate, data.Length);
                    Quaternion rotation = baseRotation;

                    if (curves.Rotation.Any(value => value != null))
                    {
                        for (int axis = 0; axis < 4; axis++)
                        {
                            if (curves.Rotation[axis] != null)
                            {
                                rotation[axis] = curves.Rotation[axis].Evaluate(time);
                            }
                        }

                        rotation = rotation.normalized;
                    }
                    else if (curves.Euler.Any(value => value != null))
                    {
                        rotation = Quaternion.Euler(Evaluate(curves.Euler, baseRotation.eulerAngles, time));
                    }

                    if (Quaternion.Dot(previousRotation, rotation) < 0f)
                    {
                        rotation = new Quaternion(-rotation.x, -rotation.y, -rotation.z, -rotation.w);
                    }

                    AnimationFrameData frame = new();
                    frame.Time = time;
                    frame.Position = Evaluate(curves.Position, basePosition, time);
                    frame.Rotation = rotation;
                    frame.Scale = Evaluate(curves.Scale, baseScale, time);

                    transform.Frames.Add(frame);
                    previousRotation = rotation;
                }

                data.Transforms.Add(transform);
            }

            return data;
        }

        /**
         * @brief `Evaluate`를 처리합니다.
         * @param curves `curves`
         * @param value 값
         * @param time 시간
         * @return 연산 또는 조회 결과
         */
        private static Vector3 Evaluate(AnimationCurve[] curves, Vector3 value, float time)
        {
            for (int axis = 0; axis < 3; axis++)
            {
                if (curves[axis] != null)
                {
                    value[axis] = curves[axis].Evaluate(time);
                }
            }

            return value;
        }
    }
}
