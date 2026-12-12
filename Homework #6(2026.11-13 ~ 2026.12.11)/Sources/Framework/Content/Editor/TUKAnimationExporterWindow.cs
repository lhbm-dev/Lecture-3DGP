using System;

using UnityEditor;
using UnityEngine;

namespace TUK.Editor
{
    /**
     * @class TUKAnimationExporterWindow
     * @brief 유니티 에디터에서 애니메이션 내보내기 설정을 입력하고 실행합니다.
     */
    internal sealed class TUKAnimationExporterWindow : TUKExporterWindow
    {
        /**
         * @brief 객체 유형을 조회하는 속성을 제공합니다.
         */
        protected override Type ObjectType
        {
            get
            {
                return typeof(AnimationClip);
            }
        }

        /**
         * @brief `TUKAnimationExporterWindow`를 엽니다.
         */
        [MenuItem("Tools/TUK/Export Animation")]
        private static void Open()
        {
            OpenWindow<TUKAnimationExporterWindow>("TUK Animation Exporter");
        }
    }
}
