using System;

using TMPro;
using UnityEditor;
using UnityEngine;

namespace TUK.Editor
{
    /**
     * @class TUKFontExporterWindow
     * @brief 유니티 에디터에서 폰트 내보내기 설정을 입력하고 실행합니다.
     */
    internal sealed class TUKFontExporterWindow : TUKExporterWindow
    {
        /**
         * @brief 객체 유형을 조회하는 속성을 제공합니다.
         */
        protected override Type ObjectType
        {
            get
            {
                return typeof(TMP_FontAsset);
            }
        }

        /**
         * @brief `TUKFontExporterWindow`를 엽니다.
         */
        [MenuItem("Tools/TUK/Export Font")]
        private static void Open()
        {
            OpenWindow<TUKFontExporterWindow>("TUK Font Exporter");
        }
    }
}
