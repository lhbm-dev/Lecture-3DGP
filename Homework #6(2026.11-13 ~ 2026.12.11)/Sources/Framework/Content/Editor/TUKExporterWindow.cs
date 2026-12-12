using System;
using System.Collections.Generic;

using UnityEditor;
using UnityEngine;

using Object = UnityEngine.Object;

namespace TUK.Editor
{
    /**
     * @class TUKExporterWindow
     * @brief 유니티 에디터에서 내보내기 대상을 선택하고 실행할 창을 제공합니다.
     */
    internal abstract class TUKExporterWindow : EditorWindow
    {
        /**
         * @brief 출력 루트.
         */
        [SerializeField] private string outputRoot = "";

        /**
         * @brief 선택된 객체 목록.
         */
        [SerializeField] private List<Object> selectedObjects = new();

        /**
         * @brief 대기 중 객체.
         */
        [SerializeField] private Object pendingObject;

        /**
         * @brief 정점 셰이더 경로.
         */
        [SerializeField] private string vertexShaderPath = "Shaders/Standard.vert.cso";

        /**
         * @brief 헐 셰이더 경로.
         */
        [SerializeField] private string hullShaderPath = "";

        /**
         * @brief 도메인 셰이더 경로.
         */
        [SerializeField] private string domainShaderPath = "";

        /**
         * @brief 지오메트리 셰이더 경로.
         */
        [SerializeField] private string geometryShaderPath = "";

        /**
         * @brief 픽셀 셰이더 경로.
         */
        [SerializeField] private string pixelShaderPath = "Shaders/Standard.frag.cso";

        /**
         * @brief scroll 위치.
         */
        private Vector2 scrollPosition;

        /**
         * @brief card 스타일.
         */
        private GUIStyle cardStyle;

        /**
         * @brief heading 스타일.
         */
        private GUIStyle headingStyle;

        /**
         * @brief 객체 유형을 조회하는 속성을 제공합니다.
         */
        protected abstract Type ObjectType
        {
            get;
        }

        /**
         * @brief allow 장면 객체 목록을 조회하는 속성을 제공합니다.
         */
        protected virtual bool AllowSceneObjects
        {
            get
            {
                return false;
            }
        }

        /**
         * @brief show 셰이더 경로를 조회하는 속성을 제공합니다.
         */
        protected virtual bool ShowShaderPaths
        {
            get
            {
                return false;
            }
        }

        /**
         * @brief 창을 엽니다.
         * @tparam TWindow 창에 사용할 타입
         * @param title `title`
         */
        protected static void OpenWindow<TWindow>(string title) where TWindow : TUKExporterWindow
        {
            TWindow window = GetWindow<TWindow>(title);
            window.minSize = new Vector2(300f, 520f);
            window.AddObjects(Selection.objects);
            window.Show();
        }

        /**
         * @brief `GUI`를 알리는 이벤트에 대응합니다.
         */
        protected virtual void OnGUI()
        {
            HandleWindowDrop();

            EnsureStyles();
            DrawHeader();

            scrollPosition = EditorGUILayout.BeginScrollView(scrollPosition);
            EditorGUILayout.BeginVertical();
            GUILayout.Space(8f);

            BeginCard();
            DrawOutputPath();
            EndCard();

            if (ShowShaderPaths)
            {
                BeginCard();
                EditorGUILayout.LabelField("Shader Settings", EditorStyles.boldLabel);
                GUILayout.Space(8f);

                vertexShaderPath = DrawPath("Vertex Shader", vertexShaderPath);
                hullShaderPath = DrawPath("Hull Shader", hullShaderPath);
                domainShaderPath = DrawPath("Domain Shader", domainShaderPath);
                geometryShaderPath = DrawPath("Geometry Shader", geometryShaderPath);
                pixelShaderPath = DrawPath("Pixel Shader", pixelShaderPath);

                EndCard();
            }

            BeginCard();
            DrawObjects();
            EndCard();

            GUILayout.Space(8f);
            EditorGUILayout.EndVertical();
            EditorGUILayout.EndScrollView();

            DrawButtons();
        }

        /**
         * @brief `EnsureStyles`를 처리합니다.
         */
        private void EnsureStyles()
        {
            if (cardStyle != null)
            {
                return;
            }

            cardStyle = new(EditorStyles.helpBox);
            cardStyle.padding = new RectOffset(14, 14, 12, 12);
            cardStyle.margin = new RectOffset(12, 12, 0, 10);

            headingStyle = new(EditorStyles.boldLabel);
            headingStyle.fontSize = 17;
            headingStyle.alignment = TextAnchor.MiddleCenter;
        }

        /**
         * @brief `Header` 렌더링 명령을 기록합니다.
         */
        private void DrawHeader()
        {
            GUILayout.Space(12f);
            EditorGUILayout.LabelField(titleContent.text, headingStyle, GUILayout.Height(28f));
            GUILayout.Space(8f);
        }

        /**
         * @brief `Buttons` 렌더링 명령을 기록합니다.
         */
        private void DrawButtons()
        {
            GUILayout.Space(8f);
            float buttonWidth = Mathf.Max(0f, (position.width - 30f) * 0.5f);

            EditorGUILayout.BeginHorizontal();
            GUILayout.Space(12f);

            using (new EditorGUI.DisabledScope(selectedObjects.Count == 0 || string.IsNullOrWhiteSpace(outputRoot)))
            {
                Color previousColor = GUI.backgroundColor;
                GUI.backgroundColor = GUI.enabled
                    ? new Color(0.35f, 0.8f, 0.65f)
                    : new Color(0.25f, 0.25f, 0.25f);

                bool export = GUILayout.Button("Export", GUILayout.Width(buttonWidth), GUILayout.Height(32f));
                GUI.backgroundColor = previousColor;

                if (export)
                {
                    Export();
                }
            }

            GUILayout.Space(6f);

            if (GUILayout.Button("Clear", GUILayout.Width(buttonWidth), GUILayout.Height(32f)))
            {
                ClearField();
            }

            GUILayout.Space(12f);
            EditorGUILayout.EndHorizontal();
            GUILayout.Space(10f);
        }

        /**
         * @brief `Card`를 시작합니다.
         */
        private void BeginCard()
        {
            EditorGUILayout.BeginVertical(cardStyle);
        }

        /**
         * @brief `Card`를 종료합니다.
         */
        private static void EndCard()
        {
            EditorGUILayout.EndVertical();
        }

        /**
         * @brief 출력 경로 렌더링 명령을 기록합니다.
         */
        private void DrawOutputPath()
        {
            EditorGUILayout.LabelField("Save Location", EditorStyles.boldLabel);
            GUILayout.Space(8f);

            EditorGUILayout.BeginHorizontal();
            outputRoot = EditorGUILayout.TextField(outputRoot, GUILayout.Height(22f));

            if (GUILayout.Button("Browse…", GUILayout.Width(82f), GUILayout.Height(22f)))
            {
                string path = EditorUtility.SaveFolderPanel("리소스 저장 경로", outputRoot, "");
                if (!string.IsNullOrEmpty(path))
                {
                    outputRoot = path;
                }
            }

            EditorGUILayout.EndHorizontal();
        }

        /**
         * @brief 경로 렌더링 명령을 기록합니다.
         * @param label `label`
         * @param value 값
         * @return 연산 또는 조회 결과
         */
        private static string DrawPath(string label, string value)
        {
            EditorGUILayout.BeginHorizontal();
            EditorGUILayout.LabelField(label, GUILayout.Width(110f));
            string result = EditorGUILayout.TextField(value, GUILayout.Height(20f));
            EditorGUILayout.EndHorizontal();
            GUILayout.Space(3f);

            return result;
        }

        /**
         * @brief 객체 목록 렌더링 명령을 기록합니다.
         */
        private void DrawObjects()
        {
            EditorGUILayout.BeginHorizontal();
            EditorGUILayout.LabelField("Selected Objects", EditorStyles.boldLabel, GUILayout.MinWidth(0f));

            if (GUILayout.Button("Add Selected", GUILayout.Width(105f), GUILayout.Height(22f)))
            {
                AddObjects(Selection.objects);
            }

            EditorGUILayout.EndHorizontal();
            GUILayout.Space(8f);

            EditorGUILayout.BeginHorizontal();
            pendingObject = EditorGUILayout.ObjectField(pendingObject, ObjectType, AllowSceneObjects);

            using (new EditorGUI.DisabledScope(!IsCompatible(pendingObject)))
            {
                if (GUILayout.Button("Add", GUILayout.Width(60f)))
                {
                    AddObject(pendingObject);
                    pendingObject = null;
                }
            }

            EditorGUILayout.EndHorizontal();
            GUILayout.Space(10f);

            for (int i = 0; i < selectedObjects.Count; i++)
            {
                Object previous = selectedObjects[i];

                EditorGUILayout.BeginHorizontal(EditorStyles.helpBox);
                GUILayout.Label((i + 1).ToString("00"), EditorStyles.centeredGreyMiniLabel, GUILayout.Width(24f));

                Texture icon = previous ? AssetPreview.GetMiniThumbnail(previous) : null;
                GUILayout.Label(icon, GUILayout.Width(20f), GUILayout.Height(20f));

                Object replacement = EditorGUILayout.ObjectField(previous, ObjectType, AllowSceneObjects);
                bool remove = GUILayout.Button(new GUIContent("×", "목록에서 제거"), GUILayout.Width(24f), GUILayout.Height(20f));
                EditorGUILayout.EndHorizontal();
                GUILayout.Space(3f);

                if (remove)
                {
                    selectedObjects.RemoveAt(i);
                    i--;
                    continue;
                }

                if (replacement != previous)
                {
                    if (!replacement || (IsCompatible(replacement) && !selectedObjects.Contains(replacement)))
                    {
                        selectedObjects[i] = replacement;
                    }
                }
            }
        }

        /**
         * @brief 창 drop를 처리합니다.
         */
        private void HandleWindowDrop()
        {
            Event current = Event.current;
            if (current.type != EventType.DragUpdated && current.type != EventType.DragPerform)
            {
                return;
            }

            Rect windowArea = new(0f, 0f, position.width, position.height);
            if (!windowArea.Contains(current.mousePosition))
            {
                return;
            }

            bool accepted = false;
            foreach (Object candidate in DragAndDrop.objectReferences)
            {
                if (IsCompatible(candidate))
                {
                    accepted = true;
                    break;
                }
            }

            DragAndDrop.visualMode = accepted ? DragAndDropVisualMode.Copy : DragAndDropVisualMode.Rejected;
            if (accepted && current.type == EventType.DragPerform)
            {
                DragAndDrop.AcceptDrag();
                AddObjects(DragAndDrop.objectReferences);
            }

            current.Use();
        }

        /**
         * @brief `Compatible` 상태에 해당하는지 확인합니다.
         * @param value 값
         * @return 조건이 충족되거나 작업이 성공하면 참, 아니면 거짓
         */
        private bool IsCompatible(Object value)
        {
            return value && ObjectType.IsInstanceOfType(value) &&
                (AllowSceneObjects || EditorUtility.IsPersistent(value));
        }

        /**
         * @brief 객체를 추가합니다.
         * @param value 값
         */
        private void AddObject(Object value)
        {
            if (IsCompatible(value) && !selectedObjects.Contains(value))
            {
                selectedObjects.Add(value);
            }
        }

        /**
         * @brief 객체 목록을 추가합니다.
         * @param objects 객체 목록
         */
        private void AddObjects(IEnumerable<Object> objects)
        {
            foreach (Object value in objects)
            {
                AddObject(value);
            }

            Repaint();
        }

        /**
         * @brief 필드를 초기화합니다.
         */
        private void ClearField()
        {
            selectedObjects.Clear();
            pendingObject = null;
            outputRoot = "";

            vertexShaderPath = "";
            hullShaderPath = "";
            domainShaderPath = "";
            geometryShaderPath = "";
            pixelShaderPath = "";
        }

        /**
         * @brief `Export`를 처리합니다.
         */
        private void Export()
        {
            selectedObjects.RemoveAll(value => !IsCompatible(value));
            if (selectedObjects.Count == 0)
            {
                Debug.LogWarning($"내보낼 {ObjectType.Name}을 창에 추가하세요.");
                return;
            }

            if (string.IsNullOrWhiteSpace(outputRoot))
            {
                Debug.LogWarning("저장할 루트 폴더를 지정하세요.");
                return;
            }

            TUKExporter.Export(
                selectedObjects.ToArray(), outputRoot.Trim(),
                vertexShaderPath.Trim().Replace('\\', '/'),
                hullShaderPath.Trim().Replace('\\', '/'),
                domainShaderPath.Trim().Replace('\\', '/'),
                geometryShaderPath.Trim().Replace('\\', '/'),
                pixelShaderPath.Trim().Replace('\\', '/'));
        }
    }
}
