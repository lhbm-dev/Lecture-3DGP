using System;

using UnityEditor;
using UnityEngine;

namespace TUK.Editor
{
    /**
     * @class TUKMaterialExporterWindow
     * @brief 유니티 에디터에서 머터리얼 내보내기 설정을 입력하고 실행합니다.
     */
    internal sealed class TUKMaterialExporterWindow : TUKExporterWindow
    {
        /**
         * @brief 객체 유형을 조회하는 속성을 제공합니다.
         */
        protected override Type ObjectType
        {
            get
            {
                return typeof(Material);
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
         * @brief `TUKMaterialExporterWindow`를 엽니다.
         */
        [MenuItem("Tools/TUK/Export Material")]
        private static void Open()
        {
            OpenWindow<TUKMaterialExporterWindow>("TUK Material Exporter");
        }
    }
}
