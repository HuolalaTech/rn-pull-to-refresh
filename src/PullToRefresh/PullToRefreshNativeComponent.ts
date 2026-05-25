import codegenNativeComponent from 'react-native/Libraries/Utilities/codegenNativeComponent';
import {
    HostComponent,
    ViewProps,
  } from 'react-native';

export interface NativePullToRefreshProps extends ViewProps {
}

export default codegenNativeComponent<NativePullToRefreshProps>('FabricPullToRefresh') as HostComponent<NativePullToRefreshProps>;
