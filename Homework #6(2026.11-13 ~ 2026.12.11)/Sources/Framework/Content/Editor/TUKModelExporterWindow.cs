using System;

using UnityEditor;
using UnityEngine;

namespace TUK.Editor
{
    /**
     * @class TUKModelExporterWindow
     * @brief 유니티 에디터에서 모델 내보내기 설정을 입력하고 실행합니다.
     */
    internal sealed class TUKModelExporterWindow : TUKExporterWindow
    {
        /**
         * @brief 객체 유형을 조회하는 속성을 제공합니다.
         */
        protected override Type ObjectType
        {
            get
            {
                return typeof(GameObject);
            }
        }

        /**
         * @brief allow 장면 객체 목록을 조회하는 속성을 제공합니다.
         */
        protected override bool AllowSceneObjects
        {
            get
            {
                return true;
            }
        }

        /**
         * @brief show 셰이더 경로를 조회하는 속성을 제공합니다.
         */
        protected override bool ShowShaderPaths
        {
            get
            {
                return true;
            }
        }

        /**
         * @brief `TUKModelExporterWindow`를 엽니다.
         */
        [MenuItem("Tools/TUK/Export Model")]
        private static void Open()
        {
            OpenWindow<TUKModelExporterWindow>("TUK Model Exporter");
        }
    }
}
