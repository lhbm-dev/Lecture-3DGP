using System.Collections.Generic;
using System.IO;
using System.Text;
using UnityEngine;

/**
 * @class ModelExporter
 * @brief 유니티 모델의 노드, 렌더링 자원과 애니메이션을 과제용 바이너리로 내보냅니다.
 */
public class ModelExporter : MonoBehaviour
{
    /**
     * @brief 출력 폴더 이름.
     */
    [SerializeField] private string outputFolderName = "Homework3Export";

    /**
     * @brief 셰이더 경로.
     */
    [SerializeField] private string shaderPath = "Resources/Shaders/Standard.hlsl";

    /**
     * @brief 시작 시 내보내기 여부.
     */
    [SerializeField] private bool exportOnStart = true;

    /**
     * @brief 애니메이션 샘플 초당 프레임 수.
     */
    [SerializeField] private float animationSampleFps = 30f;

    /**
     * @class RendererResourceRecord
     * @brief 모델 노드의 메쉬와 머터리얼 이름을 기록할 데이터 형식을 정의합니다.
     */
    private sealed class RendererResourceRecord
    {
        /**
         * @brief 메쉬 리소스 이름.
         */
        public string MeshResourceName;

        /**
         * @brief 머터리얼 리소스 이름.
         */
        public string MaterialResourceName;
    }

    /**
     * @class ModelNodeRecord
     * @brief 모델 계층의 각 노드와 로컬 변환을 직렬화할 데이터 형식을 정의합니다.
     */
    private sealed class ModelNodeRecord
    {
        /**
         * @brief 인덱스.
         */
        public int Index;

        /**
         * @brief 부모 인덱스.
         */
        public int ParentIndex;

        /**
         * @brief 이름.
         */
        public string Name;

        /**
         * @brief 로컬 위치.
         */
        public Vector3 LocalPosition;

        /**
         * @brief 로컬 회전.
         */
        public Quaternion LocalRotation;

        /**
         * @brief 로컬 스케일.
         */
        public Vector3 LocalScale;

        /**
         * @brief `Renderers`.
         */
        public readonly List<RendererResourceRecord> Renderers = new List<RendererResourceRecord>();
    }

    /**
     * @class KeyframeRecord
     * @brief 애니메이션 샘플 시점과 해당 변환을 보관하는 기록 형식을 정의합니다.
     */
    private sealed class KeyframeRecord
    {
        /**
         * @brief 시간.
         */
        public float Time;

        /**
         * @brief 위치.
         */
        public Vector3 Position;

        /**
         * @brief 회전.
         */
        public Quaternion Rotation;

        /**
         * @brief 스케일.
         */
        public Vector3 Scale;
    }

    /**
     * @class AnimationTrackRecord
     * @brief 애니메이션 트랙을 내보낼 때 사용할 데이터 형식을 정의합니다.
     */
    private sealed class AnimationTrackRecord
    {
        /**
         * @brief 대상 노드 이름.
         */
        public string TargetNodeName;

        /**
         * @brief 키프레임 목록.
         */
        public readonly List<KeyframeRecord> Keyframes = new List<KeyframeRecord>();
    }

    /**
     * @class AnimationClipRecord
     * @brief 애니메이션 클립을 내보낼 때 사용할 데이터 형식을 정의합니다.
     */
    private sealed class AnimationClipRecord
    {
        /**
         * @brief 클립 이름.
         */
        public string ClipName;

        /**
         * @brief 지속 시간.
         */
        public float Duration;

        /**
         * @brief 프레임 비율.
         */
        public float FrameRate;

        /**
         * @brief `Tracks`.
         */
        public readonly List<AnimationTrackRecord> Tracks = new List<AnimationTrackRecord>();
    }

    /**
     * @brief `ExportHomework3Resources`를 처리합니다.
     */
    [ContextMenu("Export Homework3 Resources")]
    private void ExportHomework3Resources()
    {
        string exportRoot = Path.Combine(Application.dataPath, "..", outputFolderName);
        string meshDirectory = Path.Combine(exportRoot, "Meshes");
        string materialDirectory = Path.Combine(exportRoot, "Materials");
        string modelDirectory = Path.Combine(exportRoot, "Models");
        string animationDirectory = Path.Combine(exportRoot, "Animations");

        Directory.CreateDirectory(meshDirectory);
        Directory.CreateDirectory(materialDirectory);
        Directory.CreateDirectory(modelDirectory);
        Directory.CreateDirectory(animationDirectory);

        HashSet<string> exportedMaterialPaths = new HashSet<string>();
        List<ModelNodeRecord> modelNodes = new List<ModelNodeRecord>();
        int exportedMeshCount = 0;
        int exportedMaterialCount = 0;

        ExportFrameRecursive(
            transform,
            -1,
            meshDirectory,
            materialDirectory,
            exportedMaterialPaths,
            modelNodes,
            ref exportedMeshCount,
            ref exportedMaterialCount);

        string modelPath = Path.Combine(modelDirectory, SanitizeName(transform.name) + ".bin");
        WriteModelResource(modelPath, transform.name, modelNodes);

        int exportedAnimCount = 0;
        Animator animator = GetComponent<Animator>();
        if (animator != null)
        {
#if UNITY_EDITOR
            var controller = animator.runtimeAnimatorController as UnityEditor.Animations.AnimatorController;
            if (controller != null)
            {
                HashSet<AnimationClip> uniqueClips = new HashSet<AnimationClip>();
                foreach (var layer in controller.layers)
                {
                    GetClipsFromStateGroup(layer.stateMachine, uniqueClips);
                }

                Dictionary<Transform, (Vector3 p, Quaternion r, Vector3 s)> transformBackup = BackupTransforms(transform);

                foreach (AnimationClip clip in uniqueClips)
                {
                    if (clip == null) continue;

                    AnimationClipRecord animRecord = CaptureAnimationClip(gameObject, clip, animationSampleFps);
                    string animPath = Path.Combine(animationDirectory, animRecord.ClipName + ".bin");
                    WriteAnimationResource(animPath, animRecord);
                    exportedAnimCount++;
                }

                RestoreTransforms(transformBackup);
#endif
            }
        }

        Debug.Log(
            $"<color=green><b>[내보내기 완료]</b></color> Homework #3 resource export completed.\n" +
            $"Root: {Path.GetFullPath(exportRoot)}\n" +
            $"Meshes: {exportedMeshCount}, Materials: {exportedMaterialCount}, Models: 1, Animations: {exportedAnimCount}");
    }

    /**
     * @brief `ModelExporter`를 시작합니다.
     */
    private void Start()
    {
        if (exportOnStart)
        {
            ExportHomework3Resources();
        }
    }

#if UNITY_EDITOR
    /**
     * @brief 지정한 상태 그룹의 클립을 반환합니다.
     * @param stateMachine 상태 machine
     * @param clips `clips`
     */
    private void GetClipsFromStateGroup(UnityEditor.Animations.AnimatorStateMachine stateMachine, HashSet<AnimationClip> clips)
    {
        foreach (var state in stateMachine.states)
        {
            if (state.state.motion is AnimationClip clip)
            {
                clips.Add(clip);
            }
        }
        foreach (var subMachine in stateMachine.stateMachines)
        {
            GetClipsFromStateGroup(subMachine.stateMachine, clips);
        }
    }
#endif
    /**
     * @brief capture 애니메이션 클립을 처리합니다.
     * @param rootObject 루트 객체
     * @param clip 클립
     * @param fps `fps`
     * @return 연산 또는 조회 결과
     */
    private AnimationClipRecord CaptureAnimationClip(GameObject rootObject, AnimationClip clip, float fps)
    {
        AnimationClipRecord clipRecord = new AnimationClipRecord
        {
            ClipName = SanitizeName(clip.name),
            Duration = clip.length,
            FrameRate = fps
        };

        Transform[] allTransforms = rootObject.GetComponentsInChildren<Transform>(true);
        foreach (var t in allTransforms)
        {
            clipRecord.Tracks.Add(new AnimationTrackRecord { TargetNodeName = t.name });
        }

        float timeStep = 1f / fps;
        float currentTime = 0f;

        while (currentTime <= clip.length)
        {
            clip.SampleAnimation(rootObject, currentTime);

            for (int i = 0; i < allTransforms.Length; i++)
            {
                Transform t = allTransforms[i];
                clipRecord.Tracks[i].Keyframes.Add(new KeyframeRecord
                {
                    Time = currentTime,
                    Position = t.localPosition,
                    Rotation = t.localRotation,
                    Scale = t.localScale
                });
            }

            currentTime += timeStep;
        }

        return clipRecord;
    }

    /**
     * @brief export 프레임 재귀적을 처리합니다.
     * @param current 현재 값
     * @param parentNodeIndex 부모 노드 인덱스
     * @param meshDirectory 메쉬 디렉터리
     * @param materialDirectory 머터리얼 디렉터리
     * @param exportedMaterialPaths 내보낸 머터리얼 경로 목록
     * @param modelNodes 모델 노드
     * @param exportedMeshCount 내보낸 메시 개수
     * @param exportedMaterialCount 내보낸 머터리얼 개수
     */
    private void ExportFrameRecursive(
        Transform current,
        int parentNodeIndex,
        string meshDirectory,
        string materialDirectory,
        HashSet<string> exportedMaterialPaths,
        List<ModelNodeRecord> modelNodes,
        ref int exportedMeshCount,
        ref int exportedMaterialCount)
    {
        ModelNodeRecord node = new ModelNodeRecord
        {
            Index = modelNodes.Count,
            ParentIndex = parentNodeIndex,
            Name = current.name,
            LocalPosition = current.localPosition,
            LocalRotation = current.localRotation,
            LocalScale = current.localScale
        };

        modelNodes.Add(node);

        ExportRendererResources(
            current,
            meshDirectory,
            materialDirectory,
            exportedMaterialPaths,
            node,
            ref exportedMeshCount,
            ref exportedMaterialCount);

        for (int i = 0; i < current.childCount; ++i)
        {
            ExportFrameRecursive(
                current.GetChild(i),
                node.Index,
                meshDirectory,
                materialDirectory,
                exportedMaterialPaths,
                modelNodes,
                ref exportedMeshCount,
                ref exportedMaterialCount);
        }
    }

    /**
     * @brief export 렌더러 리소스를 처리합니다.
     * @param current 현재 값
     * @param meshDirectory 메쉬 디렉터리
     * @param materialDirectory 머터리얼 디렉터리
     * @param exportedMaterialPaths 내보낸 머터리얼 경로 목록
     * @param node 노드
     * @param exportedMeshCount 내보낸 메시 개수
     * @param exportedMaterialCount 내보낸 머터리얼 개수
     */
    private void ExportRendererResources(
        Transform current,
        string meshDirectory,
        string materialDirectory,
        HashSet<string> exportedMaterialPaths,
        ModelNodeRecord node,
        ref int exportedMeshCount,
        ref int exportedMaterialCount)
    {
        Mesh mesh = null;
        Material[] materials = null;

        MeshFilter meshFilter = current.GetComponent<MeshFilter>();
        MeshRenderer meshRenderer = current.GetComponent<MeshRenderer>();
        if (meshFilter != null && meshRenderer != null)
        {
            mesh = meshFilter.sharedMesh;
            materials = meshRenderer.sharedMaterials;
        }
        else
        {
            SkinnedMeshRenderer skinnedMeshRenderer = current.GetComponent<SkinnedMeshRenderer>();
            if (skinnedMeshRenderer != null)
            {
                mesh = skinnedMeshRenderer.sharedMesh;
                materials = skinnedMeshRenderer.sharedMaterials;
            }
        }

        if (mesh == null) return;

        if (mesh.vertexCount <= 0)
        {
            Debug.LogWarning($"Skip export. Mesh has no vertices: object={current.name}, mesh={mesh.name}");
            return;
        }

        int subMeshCount = Mathf.Max(1, mesh.subMeshCount);
        for (int subMeshIndex = 0; subMeshIndex < subMeshCount; ++subMeshIndex)
        {
            string meshResourceName = BuildMeshResourceName(current, mesh, subMeshIndex, subMeshCount);
            string meshPath = Path.Combine(meshDirectory, meshResourceName + ".bin");
            WriteMeshResource(meshPath, mesh, subMeshIndex);
            ++exportedMeshCount;

            Material material = ResolveMaterial(materials, subMeshIndex);
            string materialResourceName = BuildMaterialResourceName(current, mesh, material, subMeshIndex, subMeshCount);
            string materialPath = Path.Combine(materialDirectory, materialResourceName + ".bin");
            if (!exportedMaterialPaths.Contains(materialPath))
            {
                WriteMaterialResource(materialPath, material);
                exportedMaterialPaths.Add(materialPath);
                ++exportedMaterialCount;
            }

            node.Renderers.Add(new RendererResourceRecord
            {
                MeshResourceName = meshResourceName,
                MaterialResourceName = materialResourceName
            });
        }
    }

    /**
     * @brief 머터리얼을 결정합니다.
     * @param materials `materials`
     * @param subMeshIndex sub 메쉬 인덱스
     * @return 연산 또는 조회 결과
     */
    private static Material ResolveMaterial(Material[] materials, int subMeshIndex)
    {
        if (materials == null || materials.Length == 0) return null;
        if (subMeshIndex < materials.Length) return materials[subMeshIndex];
        return materials[0];
    }

    /**
     * @brief 메쉬 리소스 이름을 구성합니다.
     * @param current 현재 값
     * @param mesh 메쉬
     * @param subMeshIndex sub 메쉬 인덱스
     * @param subMeshCount sub 메쉬 개수
     * @return 연산 또는 조회 결과
     */
    private static string BuildMeshResourceName(Transform current, Mesh mesh, int subMeshIndex, int subMeshCount)
    {
        string name = $"{SanitizeName(current.name)}_{SanitizeName(mesh.name)}";
        if (subMeshCount > 1) name += $"_SM{subMeshIndex}";
        return name;
    }

    /**
     * @brief 머터리얼 리소스 이름을 구성합니다.
     * @param current 현재 값
     * @param mesh 메쉬
     * @param material 머터리얼
     * @param subMeshIndex sub 메쉬 인덱스
     * @param subMeshCount sub 메쉬 개수
     * @return 연산 또는 조회 결과
     */
    private static string BuildMaterialResourceName(Transform current, Mesh mesh, Material material, int subMeshIndex, int subMeshCount)
    {
        string materialName = material != null ? material.name : "Default";
        string name = $"{SanitizeName(current.name)}_{SanitizeName(mesh.name)}_{SanitizeName(materialName)}";
        if (subMeshCount > 1) name += $"_SM{subMeshIndex}";
        return name;
    }

    /**
     * @brief sanitize 이름을 처리합니다.
     * @param value 값
     * @return 연산 또는 조회 결과
     */
    private static string SanitizeName(string value)
    {
        if (string.IsNullOrWhiteSpace(value)) return "Unnamed";
        StringBuilder builder = new StringBuilder(value.Length);
        foreach (char c in value)
        {
            if (char.IsLetterOrDigit(c) || c == '_') builder.Append(c);
            else if (char.IsWhiteSpace(c) || c == '-') builder.Append('_');
        }
        return builder.Length > 0 ? builder.ToString() : "Unnamed";
    }

    /**
     * @brief 메쉬 리소스를 기록합니다.
     * @param path 경로
     * @param mesh 메쉬
     * @param subMeshIndex sub 메쉬 인덱스
     */
    private void WriteMeshResource(string path, Mesh mesh, int subMeshIndex)
    {
        using (BinaryWriter writer = new BinaryWriter(File.Open(path, FileMode.Create)))
        {
            WriteTag(writer, "<Mesh>:");
            writer.Write(mesh.vertexCount);
            WriteString(writer, mesh.name);
            WriteTag(writer, "<Bounds>:");
            WriteVector3(writer, mesh.bounds.center);
            WriteVector3(writer, mesh.bounds.extents);
            WriteVector3Array(writer, "<Positions>:", mesh.vertices);
            WriteColorArray(writer, "<Colors>:", mesh.colors);
            WriteVector3Array(writer, "<Normals>:", mesh.normals);
            WriteVector2Array(writer, "<TextureCoords>:", mesh.uv);
            WriteIndices(writer, "<Indices>:", mesh.GetTriangles(subMeshIndex));
            WriteTag(writer, "</Mesh>");
        }
    }

    /**
     * @brief 머터리얼 리소스를 기록합니다.
     * @param path 경로
     * @param material 머터리얼
     */
    private void WriteMaterialResource(string path, Material material)
    {
        using (BinaryWriter writer = new BinaryWriter(File.Open(path, FileMode.Create)))
        {
            WriteTag(writer, "<Material>:");
            if (material != null)
            {
                if (material.HasProperty("_Color")) { WriteTag(writer, "<AlbedoColor>:"); WriteColor(writer, material.GetColor("_Color")); }
                if (material.HasProperty("_EmissionColor")) { WriteTag(writer, "<EmissiveColor>:"); WriteColor(writer, material.GetColor("_EmissionColor")); }
                if (material.HasProperty("_SpecColor")) { WriteTag(writer, "<SpecularColor>:"); WriteColor(writer, material.GetColor("_SpecColor")); }
                if (material.HasProperty("_Glossiness")) { WriteTag(writer, "<Glossiness>:"); writer.Write(material.GetFloat("_Glossiness")); }
                if (material.HasProperty("_Smoothness")) { WriteTag(writer, "<Smoothness>:"); writer.Write(material.GetFloat("_Smoothness")); }
                if (material.HasProperty("_Metallic")) { WriteTag(writer, "<Metallic>:"); writer.Write(material.GetFloat("_Metallic")); }
                if (material.HasProperty("_SpecularHighlights")) { WriteTag(writer, "<SpecularHighlight>:"); writer.Write(material.GetFloat("_SpecularHighlights")); }
                if (material.HasProperty("_GlossyReflections")) { WriteTag(writer, "<GlossyReflection>:"); writer.Write(material.GetFloat("_GlossyReflections")); }
            }
            WriteTag(writer, "<Shader>:");
            WriteRawShaderPath(writer, shaderPath);
        }
    }

    /**
     * @brief 모델 리소스를 기록합니다.
     * @param path 경로
     * @param modelName 모델 이름
     * @param nodes `nodes`
     */
    private void WriteModelResource(string path, string modelName, List<ModelNodeRecord> nodes)
    {
        using (BinaryWriter writer = new BinaryWriter(File.Open(path, FileMode.Create)))
        {
            WriteTag(writer, "<Model>:");
            WriteString(writer, modelName);
            WriteTag(writer, "<Nodes>:");
            writer.Write(nodes.Count);
            for (int i = 0; i < nodes.Count; ++i)
            {
                ModelNodeRecord node = nodes[i];
                WriteTag(writer, "<Node>:");
                writer.Write(node.Index);
                writer.Write(node.ParentIndex);
                WriteString(writer, node.Name);
                WriteTag(writer, "<LocalPosition>:");
                WriteVector3(writer, node.LocalPosition);
                WriteTag(writer, "<LocalRotation>:");
                WriteQuaternion(writer, node.LocalRotation);
                WriteTag(writer, "<LocalScale>:");
                WriteVector3(writer, node.LocalScale);
                WriteTag(writer, "<Renderers>:");
                writer.Write(node.Renderers.Count);
                for (int r = 0; r < node.Renderers.Count; ++r)
                {
                    WriteTag(writer, "<Renderer>:");
                    WriteString(writer, node.Renderers[r].MeshResourceName);
                    WriteString(writer, node.Renderers[r].MaterialResourceName);
                }
            }
        }
    }

    /**
     * @brief 애니메이션 리소스를 기록합니다.
     * @param path 경로
     * @param clip 클립
     */
    private void WriteAnimationResource(string path, AnimationClipRecord clip)
    {
        using (BinaryWriter writer = new BinaryWriter(File.Open(path, FileMode.Create)))
        {
            WriteTag(writer, "<Animation>:");
            WriteString(writer, clip.ClipName);
            writer.Write(clip.Duration);
            writer.Write(clip.FrameRate);

            WriteTag(writer, "<Tracks>:");
            writer.Write(clip.Tracks.Count);

            for (int t = 0; t < clip.Tracks.Count; ++t)
            {
                AnimationTrackRecord track = clip.Tracks[t];
                WriteTag(writer, "<Track>:");
                WriteString(writer, track.TargetNodeName);

                WriteTag(writer, "<Keyframes>:");
                writer.Write(track.Keyframes.Count);

                for (int k = 0; k < track.Keyframes.Count; ++k)
                {
                    KeyframeRecord key = track.Keyframes[k];
                    writer.Write(key.Time);
                    WriteVector3(writer, key.Position);
                    WriteQuaternion(writer, key.Rotation);
                    WriteVector3(writer, key.Scale);
                }
            }
            WriteTag(writer, "</Animation>");
        }
    }

    /**
     * @brief `BackupTransforms`를 처리합니다.
     * @param root 루트
     * @return 연산 또는 조회 결과
     */
    private Dictionary<Transform, (Vector3, Quaternion, Vector3)> BackupTransforms(Transform root)
    {
        var backup = new Dictionary<Transform, (Vector3, Quaternion, Vector3)>();
        foreach (var t in root.GetComponentsInChildren<Transform>(true))
        {
            backup[t] = (t.localPosition, t.localRotation, t.localScale);
        }
        return backup;
    }

    /**
     * @brief `RestoreTransforms`를 처리합니다.
     * @param backup `backup`
     */
    private void RestoreTransforms(Dictionary<Transform, (Vector3 p, Quaternion r, Vector3 s)> backup)
    {
        foreach (var pair in backup)
        {
            if (pair.Key != null)
            {
                pair.Key.localPosition = pair.Value.p;
                pair.Key.localRotation = pair.Value.r;
                pair.Key.localScale = pair.Value.s;
            }
        }
    }

    /**
     * @brief 태그를 기록합니다.
     * @param writer `writer`
     * @param value 값
     */
    private static void WriteTag(BinaryWriter writer, string value)
    {
        byte[] bytes = Encoding.UTF8.GetBytes(value);
        writer.Write((byte)bytes.Length);
        writer.Write(bytes);
    }

    /**
     * @brief `String`를 기록합니다.
     * @param writer `writer`
     * @param value 값
     */
    private static void WriteString(BinaryWriter writer, string value)
    {
        string safeValue = string.IsNullOrEmpty(value) ? "Unnamed" : value.Replace(" ", "_");
        byte[] bytes = Encoding.UTF8.GetBytes(safeValue);
        writer.Write((byte)bytes.Length);
        writer.Write(bytes);
    }

    /**
     * @brief raw 셰이더 경로를 기록합니다.
     * @param writer `writer`
     * @param value 값
     */
    private static void WriteRawShaderPath(BinaryWriter writer, string value)
    {
        byte[] bytes = Encoding.UTF8.GetBytes(value);
        writer.Write((byte)'!');
        writer.Write(bytes);
    }

    /**
     * @brief 벡터 2 배열을 기록합니다.
     * @param writer `writer`
     * @param tag 태그
     * @param values `values`
     */
    private static void WriteVector2Array(BinaryWriter writer, string tag, Vector2[] values) { WriteTag(writer, tag); writer.Write(values.Length); for (int i = 0; i < values.Length; ++i) WriteVector2(writer, values[i]); }

    /**
     * @brief 벡터 3 배열을 기록합니다.
     * @param writer `writer`
     * @param tag 태그
     * @param values `values`
     */
    private static void WriteVector3Array(BinaryWriter writer, string tag, Vector3[] values) { WriteTag(writer, tag); writer.Write(values.Length); for (int i = 0; i < values.Length; ++i) WriteVector3(writer, values[i]); }

    /**
     * @brief 색상 배열을 기록합니다.
     * @param writer `writer`
     * @param tag 태그
     * @param values `values`
     */
    private static void WriteColorArray(BinaryWriter writer, string tag, Color[] values) { WriteTag(writer, tag); writer.Write(values.Length); for (int i = 0; i < values.Length; ++i) WriteColor(writer, values[i]); }

    /**
     * @brief 인덱스 목록을 기록합니다.
     * @param writer `writer`
     * @param tag 태그
     * @param values `values`
     */
    private static void WriteIndices(BinaryWriter writer, string tag, int[] values) { WriteTag(writer, tag); writer.Write(values.Length); for (int i = 0; i < values.Length; ++i) writer.Write(values[i]); }

    /**
     * @brief 벡터 2를 기록합니다.
     * @param writer `writer`
     * @param value 값
     */
    private static void WriteVector2(BinaryWriter writer, Vector2 value) { writer.Write(value.x); writer.Write(value.y); }

    /**
     * @brief 벡터 3를 기록합니다.
     * @param writer `writer`
     * @param value 값
     */
    private static void WriteVector3(BinaryWriter writer, Vector3 value) { writer.Write(value.x); writer.Write(value.y); writer.Write(value.z); }

    /**
     * @brief `Quaternion`를 기록합니다.
     * @param writer `writer`
     * @param value 값
     */
    private static void WriteQuaternion(BinaryWriter writer, Quaternion value) { writer.Write(value.x); writer.Write(value.y); writer.Write(value.z); writer.Write(value.w); }

    /**
     * @brief 색상을 기록합니다.
     * @param writer `writer`
     * @param value 값
     */
    private static void WriteColor(BinaryWriter writer, Color value) { writer.Write(value.r); writer.Write(value.g); writer.Write(value.b); writer.Write(value.a); }
}