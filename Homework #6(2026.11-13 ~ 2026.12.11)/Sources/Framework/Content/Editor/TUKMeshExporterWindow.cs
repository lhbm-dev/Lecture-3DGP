using System;

using UnityEditor;
using UnityEngine;

namespace TUK.Editor
{
    /**
     * @class TUKMeshExporterWindow
     * @brief 유니티 에디터에서 메쉬 내보내기 설정을 입력하고 실행합니다.
     */
    internal sealed class TUKMeshExporterWindow : TUKExporterWindow
    {
        /**
         * @brief 객체 유형을 조회하는 속성을 제공합니다.
         */
        protected override Type ObjectType
        {
            get
            {
                return typeof(Mesh);
            }
        }

        /**
         * @brief `TUKMeshExporterWindow`를 엽니다.
         */
        [MenuItem("Tools/TUK/Export Mesh")]
        private static void Open()
        {
            OpenWindow<TUKMeshExporterWindow>("TUK Mesh Exporter");
        }
    }
}
