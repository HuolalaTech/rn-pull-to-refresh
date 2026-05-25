import codegenNativeComponent from 'react-native/Libraries/Utilities/codegenNativeComponent';
import codegenNativeCommands from 'react-native/Libraries/Utilities/codegenNativeCommands';
import type { ViewProps } from 'react-native';
import type { HostComponent } from 'react-native';
import type {
  DirectEventHandler,
  Int32,
} from 'react-native/Libraries/Types/CodegenTypes';

type StateChangedEvent = Readonly<{
  state: Int32;
}>;

type OffsetChangedEvent = Readonly<{
  offset: Int32;
}>;

export interface NativeProps extends ViewProps {
  refreshing: boolean;
  noMoreData?: boolean;
  manual?: boolean;
  onRefresh?: DirectEventHandler<Readonly<{}>>;
  onStateChanged?: DirectEventHandler<StateChangedEvent>;
  onOffsetChanged?: DirectEventHandler<OffsetChangedEvent>;
}

type RefreshFooterNativeComponentType = HostComponent<NativeProps>;

interface NativeCommands {
  setNativeRefreshing: (
    viewRef: React.ElementRef<RefreshFooterNativeComponentType>,
    refreshing: boolean
  ) => void;
}

export const Commands: NativeCommands = codegenNativeCommands<NativeCommands>({
  supportedCommands: ['setNativeRefreshing'],
});

export default codegenNativeComponent<NativeProps>(
  'FabricRefreshFooter'
) as RefreshFooterNativeComponentType;

